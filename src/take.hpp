// SPDX-License-Identifier: MIT
#pragma once
#include "pattern.hpp"
namespace msf {
// 125 units per tick. An integral number (2 * bpm) of units per millisecond,
// even at odd tempos. F8 is exactly 5000 units.
enum { Events=4096, PerTick=125, Beat=120000, Bar=4*Beat, LastTime=Bar*1024 };
enum RecordMode { Replace, Overdub, Loop, StepRecord };
inline unsigned positionOf(const Clock& c) {
    return c.position*PerTick+c.remainder/480;
}
inline u32 snapped(u32 time,int index) {
    if (!index) return time;
    const u32 grid=unit(index-1)*PerTick;
    return quotient(time+(grid>>1),grid)*grid;
}
struct Point {
    u32 time;
    u8 type,a,b,fresh;
    bool attack() const { return type==0x90 && b; }
    bool release() const { return type==0x80 || (type==0x90 && !b); }
    bool pedal() const { return type==0xb0 && a==64; }
};
static_assert(sizeof(Point)==8,"fixed event size");
struct Take {
    Point points[Events];
    u32 duration,in,out;
    u16 count;
    u8 loop;
    void reset() { duration=in=out=count=loop=0; }
    u32 first() const { return loop ? in : 0; }
    u32 last() const { return loop && out ? out : duration; }
    u32 span() const { return last()>first()?last()-first():0; }
    unsigned at(u32 time) const {
        unsigned low=0,high=count;
        while (low<high) {
            unsigned mid=(low+high)>>1;
            if (points[mid].time<time) low=mid+1; else high=mid;
        }
        return low;
    }
    unsigned insert(const Point& e) {
        if (count>=Events) return Events;
        int n=count++;
        while (n && points[n-1].time>e.time) { points[n]=points[n-1]; --n; }
        points[n]=e;
        return n;
    }
    void ready() {
        for (int i=0;i<count;++i) points[i].fresh=0;
    }
    void erase(int n) {
        if (n<0 || n>=count) return;
        for(int i=n+1;i<count;++i) points[i-1]=points[i];
        --count;
    }
};
struct Capture {
    u16 open[128],owed,lastIndex;
    u32 last[128];
    u8 velocity[128];
    bool pedal,full;
    void begin() { clear(*this); }
    bool write(Take& take,Point e,unsigned quant) {
        // Reserve storage for matching ends before admitting a new attack.
        bool isEnd=e.release(), isStart=e.attack();
        bool press=e.pedal() && e.b>=64, lift=e.pedal() && e.b<64;
        if (isEnd && !open[e.a]) return false;
        int reserve=owed+(isStart || (press && !pedal) ? 1 : 0);
        if (isEnd || (lift && pedal)) --reserve;
        if (take.count+1+reserve>Events) { full=true; return false; }
        if (isStart || isEnd) e.time=snapped(e.time,quant);
        u32 limitTime=take.loop ? take.last() : u32(LastTime);
        if (e.time<take.first()) e.time=take.first();
        if (isEnd && e.time<=last[e.a]) e.time=last[e.a]+1;
        e.time=minU(e.time,limitTime-(isStart ? 1u : 0u));
        e.fresh=1;
        if (isStart) { ++open[e.a]; last[e.a]=e.time; velocity[e.a]=e.b; }
        if (isEnd) --open[e.a];
        if (e.pedal()) pedal=press;
        owed=reserve;
        lastIndex=take.insert(e);
        return lastIndex<Events;
    }
    void finish(Take& take,u32 end,bool wrap=false) {
        if (end>LastTime) end=LastTime;
        for (int p=0;p<128;++p) {
            for (int n=0;n<open[p];++n) {
                u32 release=last[p]<end ? end : last[p]+1;
                take.insert(Point{release,0x80,u8(p),64,1});
            }
            if (!wrap) open[p]=0;
        }
        if (pedal) take.insert(Point{end,0xb0,64,0,1});
        if (!take.loop) {
            if (take.duration<end) take.duration=end;
            if (take.count && take.points[take.count-1].time>take.duration)
                take.duration=take.points[take.count-1].time;
        }
        take.ready();
        if (!wrap) { pedal=false; owed=0; return; }
        const bool heldPedal=pedal;
        pedal=false; owed=0;
        for(int p=0;p<128;++p) {
            unsigned remaining=open[p];
            open[p]=0;
            while (remaining--) if (!write(take,Point{take.first(),0x90,u8(p),velocity[p],0},0)) break;
        }
        if (heldPedal) write(take,Point{take.first(),0xb0,64,127,0},0);
    }
};
struct TakePlayer {
    Voice voices[128];
    u16 held[128],omitted[128];
    u32 pedals,bends;
    unsigned next,base;
    bool resync;
    void rewind(const Take& t) { base=0; next=t.at(t.first()); clear(omitted); resync=true; }
    // Ignore future ends belonging to previously released attacks. An old
    // off must not shorten a new same-pitch note after a manual passage.
    void skipPast(const Take& t) {
        resync=false;
        clear(omitted);
        for (unsigned j=0;j<next && j<t.count;++j) {
            const Point& e=t.points[j];
            if (e.fresh) continue;
            if (e.attack()) ++omitted[e.a];
            if (e.release() && omitted[e.a]) --omitted[e.a];
        }
    }
    u32 time(const Take& t,u32 position) const {
        return t.first()+(position>=base ? position-base : 0);
    }
    void end(Output& out) {
        for (int n=0;n<128;++n) { out.off(voices[n]); held[n]=0; }
        out.lift(pedals);
        for (int c=0;bends && c<Addresses;++c) {
            if (bends & (1u<<c)) out.message(0xe0,c,0,64);
        }
        pedals=bends=0; clear(omitted); resync=true;
    }
    void emit(Output& out,Point e,int channel,int transpose,bool mono=false) {
        if (e.attack()) {
            if (mono) {
                for (int n=0;n<128;++n) if (held[n]) {
                    omitted[n]+=held[n];
                    held[n]=0; out.off(voices[n]);
                }
            }
            if (!held[e.a]) out.on(voices[e.a],channel,int(e.a)+transpose,e.b);
            if (held[e.a]<65535) ++held[e.a];
        } else if (e.release()) {
            if (omitted[e.a]) { --omitted[e.a]; return; }
            if (held[e.a] && !--held[e.a]) out.off(voices[e.a],e.b);
        } else {
            if (e.pedal()) { out.pedal(pedals,channel,e.b); return; }
            if (e.type==0xe0) {
                if (e.a==0 && e.b==64) bends&=~(1u<<channel);
                else bends|=1u<<channel;
            }
            if (e.type==0xa0) e.a=limit(int(e.a)+transpose,0,127);
            out.message(e.type,channel,e.a,(e.type==0xc0 || e.type==0xd0)?0:e.b);
        }
    }
    template<class T> void play(Output& out,T& t,bool audible,u32 position,Capture* capture) {
        Take& take=t.take;
        // A frame can cross short loops multiple times. Bound the work on a
        // delayed frame while keeping phase and releasing every previous voice.
        for(int wraps=0;wraps<48;++wraps) {
            if (base>position) { rewind(take); end(out); }
            const u32 elapsed=time(take,position);
            // After a mute, seek, STOP or a non-zero loop entry, pair old
            // releases before accepting another attack of the same pitch.
            if (audible && resync) skipPast(take);
            if (!audible) resync=true;
            while (next<take.count && take.points[next].time<=elapsed &&
                   (!take.loop || take.points[next].time<take.last() ||
                    (take.points[next].time==take.last() && take.points[next].release()))) {
                Point e=take.points[next++];
                if (!e.fresh && audible) emit(out,e,t.address(),t.transpose,t.mode==Mono);
            }
            // An edited/imported take may finish with sustain down or bend set.
            if (!take.loop && !capture && next==take.count && elapsed>=take.duration && (pedals || bends))
                end(out);
            if (!take.loop || !take.span() || elapsed<take.last()) return;
            end(out);
            if (capture) capture->finish(take,take.last(),true);
            base+=take.span();
            if (wraps==46 && position-base>=take.span())
                base=position-modulo(position-base,take.span());
            next=take.at(take.first());
        }
    }
};
} // namespace msf
