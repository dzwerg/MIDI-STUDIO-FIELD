// SPDX-License-Identifier: MIT
#pragma once
#include "midi.hpp"
namespace msf {
enum { Banks=8, PPQ=960, Pulse=PPQ/24, Rates=9, History=12 };
inline unsigned unit(unsigned index) {
    static const u16 lengths[Rates] = {960,640,480,320,240,160,120,80,60};
    return lengths[index<Rates ? index : 4];
}
inline const char* division(unsigned index) {
    static const char* const names[]={"1/4","1/4T","1/8","1/8T","1/16","1/16T","1/32","1/32T","1/64"};
    return names[index<Rates ? index : 4];
}
struct Tone { u8 pitch,velocity; u16 length; };
struct Step {
    Tone tones[Voices];
    u8 count,gate,chance,repeat;
    i8 micro;
    u8 tie,ccOn,cc,value;
    void init() { clear(*this); chance=100; repeat=1; }
    int find(int pitch) const {
        for (int i=0;i<count;++i) if (tones[i].pitch==pitch) return i;
        return -1;
    }
    void erase(int n) {
        if (n<0 || n>=count) return;
        for (int i=n+1;i<count;++i) tones[i-1]=tones[i];
        clear(tones[--count]);
    }
    int put(int pitch,int vel,int length=0) {
        if (pitch<0 || pitch>127) return -1;
        int n=find(pitch);
        if (n<0) {
            if (count>=Voices) return -1;
            n=count++;
        }
        tones[n]=Tone{u8(pitch),u8(limit(vel,1,127)),u16(limit(length,0,65535))};
        return n;
    }
};
struct Pattern {
    u8 length,rate,swing,loop,in,out;
    // Out is exclusive. Zero follows the end when the pattern grows.
    int first() const { return loop && in<length ? in : 0; }
    int last() const { return loop && out>in && out<=length ? out : length; }
    void resize(int n) {
        length=limit(n,1,Steps);
        if (in>=length) in=length-1;
        if (out>=length) out=0;
    }
    Step steps[Steps];
    void init() {
        length=16; rate=4; swing=in=out=0; loop=1;
        for(int i=0;i<Steps;++i) steps[i].init();
    }
    unsigned ticks(int index,int tone,int gate) const {
        const Step& s=steps[index];
        unsigned value=s.tones[tone].length;
        if (!value) value=unit(rate)*(s.gate?s.gate:gate)/100;
        return value?value:1;
    }
    int offset(int index) const {
        const int percent=(index&1 ? swing : 0) + steps[index].micro;
        return (int(unit(rate))*limit(percent,-24,74))/100;
    }
};
struct TrackPatterns {
    Pattern banks[Banks];
    u8 selected;
    void init() { selected=0; for(int i=0;i<Banks;++i) banks[i].init(); }
    Pattern& current() { return banks[selected]; }
};
// Bounded shared storage, independent histories by track and bank.
// A new edit invalidates only redo entries for that particular source.
template<int Depth> struct UndoRing {
    u8 owner[Depth],first,count;
    bool undone[Depth];
    void reset() { first=count=0; }
    int last() const { return (first+count+Depth-1)%Depth; }
    int push(int id) {
        for (int j=0;j<count;++j) {
            int n=(first+j)%Depth;
            if (owner[n]==id && undone[n]) owner[n]=255;
        }
        if (count==Depth) { first=(first+1)%Depth; --count; }
        ++count;
        const int n=last();
        owner[n]=id; undone[n]=false;
        return n;
    }
    int pop(int id,bool redo) {
        for (int j=0;j<count;++j) {
            int n=(first+(redo?j:count-1-j))%Depth;
            if (owner[n]==id && undone[n]==redo) {
                undone[n]=!redo;
                return n;
            }
        }
        return -1;
    }
};
struct PatternEdit {
    UndoRing<History> history;
    Pattern log[History],scratch,clip;
    Step stepClip;
    u8 cursor,tone;
    bool stepValid,through,clipValid,clipCC;
    void save(TrackPatterns& p,int t) {
        log[history.push(t*Banks+p.selected)]=p.current();
    }
    bool swap(TrackPatterns& p,int t,bool redo) {
        int n=history.pop(t*Banks+p.selected,redo);
        if (n<0) return false;
        scratch=p.current(); p.current()=log[n]; log[n]=scratch;
        cursor=limit(cursor,0,p.current().length-1);
        tone=0;
        return true;
    }
};
struct TimedVoice { Voice voice; u32 until; };
struct Lane {
    TimedVoice playing[128];
    Step repeatStep;
    u32 start,next,repeatAt,gap,pedals;
    u8 index,head,repeats;
    bool first,finished;
    void rewind(const Pattern& p,u32 at=0) {
        first=true; finished=false;
        index=p.first(); head=255; repeats=0;
        start=at;
        int offset=p.offset(index);
        next=at+(offset>0?offset:0);
    }
    void release(Output& out) {
        for (unsigned i=0;i<128;++i) out.off(playing[i].voice);
        out.lift(pedals);
        repeats=0;
    }
    void expire(Output& out,u32 t) {
        for (unsigned i=0;i<128;++i) if (playing[i].voice.dest && due(t,playing[i].until))
            out.off(playing[i].voice);
    }
    template<class T> void trigger(Output& out,const T& track,const Step& st,u32 at,u32 span,bool tied) {
        if (st.ccOn) {
            if (st.cc==64) out.pedal(pedals,track.address(),st.value);
            else out.cc(track.address(),st.cc,st.value);
        }
        if (track.mode==Mono && st.count) {
            for (int n=0;n<128;++n) out.off(playing[n].voice);
        }
        const unsigned gate = st.gate ? st.gate : track.gate;
        for (int i=0;i<st.count;++i) {
            const Tone& tone=st.tones[i];
            int pitch=int(tone.pitch)+track.transpose;
            if (pitch<0 || pitch>127) continue;
            TimedVoice& v=playing[pitch];
            unsigned duration=tone.length ? tone.length : (span*gate)/100;
            if (st.repeat>1) duration=minU(duration,span);
            if (!tied || !v.voice.dest || v.voice.dest!=track.address()+1) {
                out.off(v.voice);
                out.on(v.voice,track.address(),pitch,tone.velocity);
            }
            v.until=at+(duration ? duration : 1);
            if (track.mode==Mono) break;
        }
    }
    // Consume a step once. Both automatic playback and the manual keyboard
    // use exactly this cursor, including swing, offsets and loop boundaries.
    void advanceCursor(const Pattern& p) {
        const u32 at=next;
        if (index<p.first() || index>=p.last()) index=p.first();
        head=index; repeats=0; start+=unit(p.rate);
        if (++index>=p.last()) { finished=!p.loop; index=p.first(); }
        next=finished ? start : start+p.offset(index);
        if (due(at,next)) next=at+1;
        first=false;
    }
    template<class T> void advance(Output& out,T& track,bool audible,u32 end,u32& random) {
        Pattern& p=track.patterns.current();
        const u32 width=unit(p.rate);
        // Events can fall on either side of the grid. A late step's repeats
        // never overtake the actual onset of its successor.
        for(int work=0;work<192;++work) {
            const bool roll=repeats && int(repeatAt-next)<0;
            const u32 at=roll ? repeatAt : next;
            if ((finished && !roll) || !due(end,at)) break;
            if (roll) {
                expire(out,at);
                if (audible) trigger(out,track,repeatStep,at,gap,false);
                --repeats;
                repeatAt+=gap;
                continue;
            }
            advanceCursor(p);
            const Step& st=p.steps[head];
            random^=random<<13;
            random^=random>>17;
            random^=random<<5;
            bool play=audible && (random%100)<st.chance;
            if (!st.tie || !play) expire(out,at);
            if (play && st.tie) {
                for (int n=0;n<128;++n) if (playing[n].voice.dest) {
                    if (due(next,playing[n].until)) playing[n].until=next;
                }
            }
            if (play && (st.count || st.ccOn)) {
                const int num=limit(st.repeat,1,8);
                gap=quotient(next-at,num);
                if (!gap) gap=1;
                // Tie on the next step bridges even short gates.
                const bool bridge=!finished && p.steps[index].tie && num==1;
                trigger(out,track,st,at,num>1 ? gap : width,st.tie);
                if (bridge) for (int n=0;n<128;++n) if (playing[n].voice.dest && due(next,playing[n].until))
                    playing[n].until=next;
                if (num>1) {
                    repeatStep=st;
                    repeats=num-1;
                    repeatAt=at+gap;
                }
            }
        }
        expire(out,end);
        if (finished && due(end,next)) out.lift(pedals);
    }
};
struct Clock {
    u32 position,stamp,remainder,clockAt,lastPulse;
    void rewind(u32 now) { position=0; stamp=now; remainder=0; clockAt=Pulse; lastPulse=now; }
    u32 advance(u32 ms,unsigned bpm) {
        const unsigned elapsed=ms-stamp;
        if (int(elapsed)<=0) return position;
        stamp=ms;
        // elapsed is bounded by the transport watchdog. Preserve the fraction.
        const u32 acc=elapsed*bpm*PPQ+remainder;
        remainder=acc%60000;
        position+=acc/60000;
        return position;
    }
};
} // namespace msf
