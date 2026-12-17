// SPDX-License-Identifier: MIT
#pragma once
#include "smf_read.hpp"
namespace msf {
enum MidiTask { ImportMidi, ExportTakes, ExportSequence, ExportMix };
inline const char* midiTask(unsigned i) {
    static const char* const names[]={"IMPORT","TAKES","PATTERN","MIX"};
    return names[i];
}
// Render only into the local queue. No driver, global playhead or live note
// ownership is touched, even when both sources sound the same pitch.
struct MidiRender {
    Output sink;
    Lane lane;
    TakePlayer player;
    bool collect(Port& port,Take& take,u32 at) {
        if (port.fault) return false;
        while (port.tail!=port.head) {
            if (take.count==Events) return false;
            u32 word=port.data[port.tail++&(Port::Capacity-1)];
            take.points[take.count++]=Point{at,u8((word>>8)&0xf0),u8(word>>16),u8(word>>24),0};
        }
        return true;
    }
    u32 nextLane() const {
        // The last step of a one-shot pattern can still owe releases.
        u32 tick=lane.finished && !lane.pedals ? ~0u : lane.next;
        if (lane.repeats) tick=minU(tick,lane.repeatAt);
        for (const TimedVoice& v:lane.playing)
            if (v.voice.dest) tick=minU(tick,v.until);
        return tick==~0u?tick:tick*PerTick;
    }
    u32 nextTake(const Take& t) const {
        if (player.next<t.count && (!t.loop || t.points[player.next].time<t.last()))
            return player.base+t.points[player.next].time-t.first();
        if (t.loop || player.pedals || player.bends) return player.base+t.span();
        return ~0u;
    }
    SmfResult render(Project& song,Project& mix,int mode,unsigned bars,int only=-1) {
        if (mode<ExportTakes || mode>ExportMix || bars<1 || bars>128) return BadData;
        bool solo=false,any=false;
        for (Track& t:song.tracks) if (t.solo) solo=true;
        mix.bpm=song.bpm;
        copyName(mix.name,song.name);
        for (int i=0;i<Tracks;++i) {
            Track& t=song.tracks[i];
            Take& take=mix.tracks[i].take;
            mix.tracks[i].channel=t.channel;
            take.reset();
            if (only>=0 && only!=i) continue;
            if (mode==ExportTakes) {
                take.duration=t.take.duration;
                for (int j=0;j<t.take.count;++j) {
                    Point e=t.take.points[j];
                    if (e.attack() || e.release() || e.type==0xa0) {
                        int pitch=int(e.a)+t.transpose;
                        if (pitch<0 || pitch>127) continue;
                        e.a=pitch;
                    }
                    take.points[take.count++]=e;
                }
            } else {
                if (mode==ExportMix && (!t.enabled || t.mute || (solo && !t.solo) || !t.source)) continue;
                bool sequence=mode==ExportSequence || (t.source&PatternOnly);
                bool events=mode==ExportMix && (t.source&TakeOnly) && t.take.count;
                Track* source=&t;
                u32 length=bars*Bar;
                if (only==i && mode==ExportSequence) {
                    // Render exactly one whole pattern, even when its playback
                    // loop covers a smaller range. Never modify the live bank.
                    Track& temp=mix.tracks[i];
                    static_cast<TrackOptions&>(temp)=t;
                    temp.patterns.selected=0;
                    Pattern& p=temp.patterns.current();
                    p=t.patterns.current(); p.loop=0;
                    length=p.length*unit(p.rate)*PerTick;
                    source=&temp;
                }
                take.duration=length;
                clear(lane); clear(player); clear(sink);
                Port& port=sink.bus(t.address());
                port.online=true;
                lane.rewind(source->patterns.current());
                player.rewind(t.take);
                u32 random=0xf17e8911u+unsigned(i);
                for (int hops=0;hops<100000;++hops) {
                    u32 seq=sequence?nextLane():~0u;
                    u32 rec=events?nextTake(t.take):~0u;
                    u32 when=minU(seq,rec);
                    if (when>=length) break;
                    if (when==seq) lane.advance(sink,*source,true,quotient(when,PerTick),random);
                    if (when==rec) player.play(sink,t,true,when,0);
                    if (!collect(port,take,when) || hops==99999) return TooFull;
                }
                lane.release(sink); player.end(sink);
                if (!collect(port,take,length)) return TooFull;
            }
            if (take.count) any=true;
        }
        return any?MidiOk:NoMusic;
    }
};
struct MidiWriter {
    u8* data;
    u32 at,room,start,last;
    bool ok;
    unsigned cursor[Tracks];
    void byte(unsigned v) {
        if (at>=room) { ok=false; return; }
        data[at++]=u8(v);
    }
    void word(unsigned n) { byte(n>>8); byte(n); }
    void wide(u32 n) { word(n>>16); word(n); }
    void vlq(u32 value) {
        if (value>0x0fffffffu) { ok=false; return; }
        if (value>=0x200000) byte(0x80|((value>>21)&127));
        if (value>=0x4000) byte(0x80|((value>>14)&127));
        if (value>=0x80) byte(0x80|((value>>7)&127));
        byte(value&127);
    }
    void begin() {
        wide(SmfTrack); wide(0);
        start=at; last=0;
    }
    void delta(u32 units) {
        const u32 tick=quotient(units+PerTick/2,PerTick);
        if (tick<last) { ok=false; return; }
        vlq(tick-last); last=tick;
    }
    void end(u32 duration) {
        delta(duration); byte(0xff); byte(0x2f); byte(0);
        if (!ok) return;
        u32 save=at;
        at=start-4; wide(save-start); at=save;
    }
    void event(const Point& e,unsigned channel) {
        delta(e.time); byte(e.type|channel); byte(e.a);
        if (e.type!=0xc0 && e.type!=0xd0) byte(e.b);
    }
    u32 write(const Project& p,u8* buffer,u32 capacity,unsigned format) {
        if (format>1 || !p.bpm) return 0;
        data=buffer; room=capacity; at=0; ok=true;
        wide(SmfHeader); wide(6); word(format); word(format?Tracks+1:1); word(PPQ);
        begin();
        byte(0); byte(0xff); byte(3); byte(12);
        for (int j=0;j<12;++j) byte(p.name[j]);
        byte(0); byte(0xff); byte(0x51); byte(3);
        u32 tempo=quotient(60000000u+p.bpm/2,p.bpm);
        byte(tempo>>16); word(tempo);
        byte(0); byte(0xff); byte(0x58); byte(4);
        byte(4); byte(2); byte(24); byte(8);
        if (format) {
            end(0);
            for (int i=0;i<Tracks && ok;++i) {
                const Track& t=p.tracks[i];
                begin();
                byte(0); byte(0xff); byte(3); byte(6);
                wide(0x4d534620); byte('T'); byte('1'+i);
                for (int j=0;j<t.take.count;++j) event(t.take.points[j],t.channel);
                end(t.take.duration);
            }
        } else {
            clear(cursor);
            u32 duration=0;
            while (ok) {
                int best=-1;
                u32 time=~0u;
                for (int i=0;i<Tracks;++i) {
                    const Take& t=p.tracks[i].take;
                    if (t.duration>duration) duration=t.duration;
                    if (cursor[i]<t.count && t.points[cursor[i]].time<time) {
                        time=t.points[cursor[i]].time; best=i;
                    }
                }
                if (best<0) break;
                const Track& t=p.tracks[best];
                event(t.take.points[cursor[best]++],t.channel);
            }
            end(duration);
        }
        return ok?at:0;
    }
};
} // namespace msf
