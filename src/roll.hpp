// SPDX-License-Identifier: MIT
#pragma once
#include "take.hpp"
namespace msf {
enum EditKind { MoveTime, ChangeLength, ChangeValue, Transpose, Quantize };
inline void copyTake(Take& dst,const Take& src) {
    dst.duration=src.duration; dst.in=src.in; dst.out=src.out; dst.loop=src.loop; dst.count=src.count;
    for (int i=0;i<src.count;++i) dst.points[i]=src.points[i];
}
struct TakeLog {
    enum { Depth=8 };
    Take items[Depth];
    UndoRing<Depth> history;
    u8 kind;
    u32 stamp;
    void reset() { history.reset(); kind=0; }
    void save(const Take& t,int id,u32 now,int coalesce=0) {
        if (coalesce && coalesce==kind && now-stamp<300 && history.count &&
            history.owner[history.last()]==id && !history.undone[history.last()]) { stamp=now; return; }
        kind=coalesce; stamp=now;
        copyTake(items[history.push(id)],t);
    }
    bool restore(Take& t,int id,bool redo,Take& scratch) {
        int n=history.pop(id,redo);
        if (n<0) return false;
        copyTake(scratch,t); copyTake(t,items[n]); copyTake(items[n],scratch);
        kind=0;
        return true;
    }
};
enum Tool { SelectChord, SelectRange, SelectAll, Deselect, SnapNotes, SwitchCC, Undo, Redo, ToolCount };
struct PianoRoll {
    TakeLog log;
    Take work,clip;
    Point merge[Events];
    u16 pair[Events],front[128],back[128],focus,selected;
    u8 marked[Events],pitch,velocity,grid,zoom,cc,value;
    u32 time,length,anchor;
    bool automation,snap,ranging;
    void init() {
        log.reset(); clip.reset(); focus=Events; selected=0;
        pitch=60; velocity=100; grid=4; zoom=2; cc=74; value=64; time=0;
        automation=ranging=false; snap=true; length=anchor=0;
    }
    u32 width() const { return unit(grid)*PerTick; }
    u32 increment() const { return snap?width():u32(PerTick); }
    u32 noteLength() const { return length?length:width(); }
    u32 span() const { return width()*(4u<<zoom); }
    u32 start() const {
        const u32 w=span();
        return time<w/2 ? 0 : (time-w/2)-modulo(time-w/2,width());
    }
    bool shown(const Point& e) const { return automation ? e.type==0xb0 : !e.release(); }
    void link(const Take& t) {
        // Pair repeated pitches FIFO. Reuse an unpaired attack's slot as next.
        for (int p=0;p<128;++p) front[p]=back[p]=Events;
        for (int i=0;i<t.count;++i) {
            const Point& e=t.points[i];
            unsigned p=e.a;
            pair[i]=Events;
            if (e.attack()) {
                if (front[p]==Events) front[p]=i;
                else pair[back[p]]=i;
                back[p]=i;
            } else if (e.release() && front[p]!=Events) {
                unsigned n=front[p];
                front[p]=pair[n];
                pair[n]=i; pair[i]=n;
            }
        }
        for (int p=0;p<128;++p) while (front[p]!=Events) {
            unsigned n=front[p]; front[p]=pair[n]; pair[n]=Events;
        }
    }
    void deselect() { clear(marked); selected=0; log.kind=0; }
    void follow(const Take& t) {
        if (focus>=t.count) { focus=Events; return; }
        const Point& e=t.points[focus];
        time=e.time;
        if (e.attack()) { pitch=e.a; velocity=e.b; }
        else if (e.type==0xb0) { cc=e.a; value=e.b; }
    }
    void seek(const Take& t) {
        focus=Events;
        for (int i=0;i<t.count;++i) if (shown(t.points[i])) {
            focus=i;
            if (t.points[i].time>=time) break;
        }
        follow(t);
    }
    void locate(const Take& t,bool nearby=false) {
        focus=Events;
        for (int i=0;i<t.count;++i) {
            const Point& e=t.points[i];
            if (e.time>time) break;
            if (!shown(e)) continue;
            bool match=e.time==time;
            if (e.attack() && pair[i]<t.count && t.points[pair[i]].time>time) match=true;
            if (!match) continue;
            // The first data byte is a pitch only on a note. Controllers
            // and other events remain reachable via the event list.
            if (automation ? e.a==cc : e.attack() && e.a==pitch) {
                focus=i;
                return;
            }
            if (nearby && e.time==time &&
                (focus==Events || (e.attack() && !t.points[focus].attack()))) focus=i;
        }
        if (nearby && focus<t.count) follow(t);
    }
    void open(const Take& t) {
        link(t); deselect(); ranging=false;
        locate(t,true);
    }
    void browse(const Take& t,int delta) {
        int step=delta>0?1:-1;
        int i=focus;
        if (i>=t.count) {
            if (step==1) {
                i=-1;
                while (i+1<t.count && t.points[i+1].time<time) ++i;
            } else {
                i=t.count;
                while (i && t.points[i-1].time>time) --i;
            }
        }
        for (i+=step;i>=0 && i<t.count;i+=step) if (shown(t.points[i])) {
            focus=i;
            delta-=step;
            if (!delta) break;
        }
        log.kind=0;
        follow(t);
    }
    bool chosen(int i) const {
        return selected ? marked[i]!=0 : focus==i;
    }
    bool included(const Take& t,int i) const {
        if (t.points[i].release()) return pair[i]<t.count && chosen(pair[i]);
        return chosen(i);
    }
    void toggle(const Take& t) {
        if (focus>=t.count) return;
        marked[focus]^=1;
        if (marked[focus]) ++selected; else --selected;
        log.kind=0;
    }
    void group(const Take& t,bool chord) {
        deselect(); ranging=false;
        for (int i=0;i<t.count;++i) {
            const Point& e=t.points[i];
            if (chord ? e.attack() && e.time==time : shown(e)) {
                marked[i]=1; ++selected;
            }
        }
    }
    void copy(const Take& t) {
        clip.reset();
        for (int i=0;i<t.count;++i) if (included(t,i)) {
            Point e=t.points[i];
            if (!clip.count) clip.duration=e.time;
            e.time-=clip.duration;
            clip.points[clip.count++]=e;
        }
        if (clip.count) clip.duration=clip.points[clip.count-1].time;
    }
    void sort() {
        // Stable bottom-up merge. Never recurse on the firmware stack.
        int n=work.count;
        Point* src=work.points;
        Point* dst=merge;
        for (int w=1;w<n;w*=2) {
            for (int base=0;base<n;base+=w*2) {
                int i=base,j=base+w;
                int mid=minU(j,n),end=minU(j+w,n);
                for (int k=base;k<end;++k)
                    dst[k]=(i<mid && (j>=end || src[i].time<=src[j].time))?src[i++]:src[j++];
            }
            Point* tmp=src; src=dst; dst=tmp;
        }
        if (src!=work.points) for (int i=0;i<n;++i) work.points[i]=src[i];
    }
    void prepare(const Take& t) {
        copyTake(work,t);
        for (int i=0;i<t.count;++i)
            work.points[i].fresh=(marked[i]?1:0)|(i==focus?2:0);
    }
    void commit(Take& t,int id,u32 now,int kind=0) {
        sort();
        log.save(t,id,now,kind);
        focus=Events; selected=0;
        clear(marked);
        for (int i=0;i<work.count;++i) {
            Point& e=work.points[i];
            if (e.fresh&1) { marked[i]=1; ++selected; }
            if (e.fresh&2) focus=i;
            e.fresh=0;
        }
        if (work.count && work.points[work.count-1].time>work.duration)
            work.duration=work.points[work.count-1].time;
        copyTake(t,work);
        link(t); follow(t);
    }
    bool insert(const Take& t,int p,int vel) {
        const int n=automation?1:2;
        const u32 cap=t.loop?t.duration:u32(LastTime);
        if (t.count+n>Events || time>=cap) return false;
        copyTake(work,t);
        if (automation) work.points[work.count++]=Point{time,0xb0,cc,value,2};
        else {
            if (p<0 || p>127) return false;
            work.points[work.count++]=Point{time,0x90,u8(p),u8(limit(vel,1,127)),2};
            work.points[work.count++]=Point{minU(cap,time+noteLength()),0x80,u8(p),64,0};
        }
        return true;
    }
    bool split(const Take& t) {
        if (automation) return false;
        prepare(t);
        for (int i=0;i<t.count;++i) {
            const Point& e=t.points[i];
            if (!e.attack() || pair[i]>=t.count || (selected && !marked[i])) continue;
            if (e.time>=time || t.points[pair[i]].time<=time) continue;
            if (work.count+2>Events) return false;
            work.points[work.count++]=Point{time,0x80,e.a,64,0};
            work.points[work.count++]=Point{time,0x90,e.a,e.b,u8(marked[i])};
        }
        return work.count>t.count;
    }
    bool paste(const Take& t) {
        const u32 cap=t.loop?t.duration:u32(LastTime);
        if (!clip.count || t.count+clip.count>Events || time>=cap || clip.duration>cap-time)
            return false;
        copyTake(work,t);
        bool first=true;
        for (int i=0;i<clip.count;++i) {
            Point e=clip.points[i];
            e.time+=time;
            e.fresh=e.release()?0:first?3:1;
            if (!e.release()) first=false;
            work.points[work.count++]=e;
        }
        return true;
    }
    bool erase(const Take& t) {
        work.reset(); work.duration=t.duration; work.in=t.in; work.out=t.out; work.loop=t.loop;
        for (int i=0;i<t.count;++i) if (!included(t,i))
            work.points[work.count++]=t.points[i];
        return work.count<t.count;
    }
    bool change(const Take& t,int action,int delta,bool fine=false) {
        if (!selected && focus>=t.count) return false;
        const int cap=t.loop?int(t.duration):int(LastTime);
        prepare(t);
        // A time range may include CC, pressure, program and bend events.
        // On a mixed selection, length and velocity belong to notes only.
        bool notesOnly=false;
        if (selected && (action==ChangeLength || action==ChangeValue))
            for (int i=0;i<t.count;++i) if (marked[i] && t.points[i].attack()) {
                notesOnly=true; break;
            }
        bool any=false;
        for (int i=0;i<t.count;++i) {
            if (!chosen(i) || t.points[i].release() || (notesOnly && !t.points[i].attack())) continue;
            Point& e=work.points[i];
            Point* end=e.attack() && pair[i]<t.count ? &work.points[pair[i]] : 0;
            if (e.attack() && !end) return false;
            if (action==MoveTime || action==Quantize) {
                int shift=action==Quantize ? int(snapped(e.time,grid+1))-int(e.time)
                                           : delta*int(fine?u32(PerTick):width());
                if (int(e.time)+shift<0 || int(end?end->time:e.time)+shift>cap) return false;
                e.time+=shift;
                if (end) end->time+=shift;
                any|=shift!=0;
            } else if (action==Transpose && end) {
                int p=e.a+delta;
                if (p<0 || p>127) return false;
                e.a=end->a=p;
                any=true;
            } else if (action==ChangeLength && end) {
                if (int(e.time)>=cap) return false;
                int next=limit(int(end->time)+delta*int(fine?u32(PerTick):width()),int(e.time)+1,cap);
                any|=u32(next)!=end->time;
                end->time=next;
            } else if (action==ChangeLength && (e.type==0xb0 || e.type==0xa0)) {
                e.a=limit(e.a+delta,0,e.type==0xb0?119:127);
                any=true;
            } else if (action==ChangeValue) {
                if (e.type==0xc0 || e.type==0xd0) e.a=limit(e.a+delta,0,127);
                else if (e.type==0xe0) {
                    int bend=limit((e.a+(e.b<<7))+delta*(fine?1:128),0,16383);
                    e.a=bend&127; e.b=bend>>7;
                } else e.b=limit(e.b+delta,end?1:0,127);
                any=true;
            }
        }
        return any;
    }
};
} // namespace msf
