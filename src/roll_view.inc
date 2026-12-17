    int rollX(u32 t,u32 begin,u32 span) {
        if (t<=begin) return 40;
        if (t>=begin+span) return 472;
        return 40+quotient((t-begin)*432u,span);
    }
    void pianoRoll() {
        PianoRoll& r=s->roll;
        Take& t=s->track().take;
        bool main=s->page==Recorder;
        const bool cc=!main && r.automation;
        u32 pos=s->players[s->active].time(t,positionOf(s->clock));
        const u32 here=main?(s->running?minU(pos,LastTime):s->takeTime[s->active]):r.time;
        const u32 span=r.span();
        const u32 first=here<span/2?0:(here-span/2)-modulo(here-span/2,r.width()),last=first+span;
        int pitch=r.pitch;
        if (main) {
            r.link(t);
            for (int i=t.count-1;i>=0;--i) if (t.points[i].attack() && (!s->running || t.points[i].time<=here)) {
                pitch=t.points[i].a; break;
            }
        }
        const int low=limit(pitch-9,0,110);
        const Point* e=!main && r.focus<t.count?&t.points[r.focus]:0;
        label(9,40,cc?"CC EDIT":"PIANO ROLL",Dim,1);
        if (t.loop || t.in || t.out) {
            b.start(t.loop?"LOOP ":"OFF ").num(quotient(t.in,PerTick)).add(" - ")
                .num(quotient(t.out?t.out:t.duration,PerTick));
            label(123,40,b.data,t.loop?Mint:Dim,1);
        }
        if (!main) right(468,40,r.ranging?"RANGE":b.start("SELECTED ").num(r.selected).data,Mint,1);
        box(8,53,464,110,Panel);
        for (int i=0;i<18;++i) {
            int p=low+i,y=156-6*i;
            if (cc) {
                if (i%4==0) label(12,y,b.start().num(i*7).data,Dim,1);
                if (i%4==0) box(40,y,432,1,Raised);
            } else {
                const bool dark=(0x54a>>modulo(p,12))&1;
                box(9,y,27,5,p==pitch?Gold:dark?Line:Gray);
                if (p==pitch || (!modulo(p,12) && (p+1<pitch || p>pitch+1)))
                    label(11,y,noteName(p),Bg,1);
                if (dark) box(40,y,432,6,Bg);
            }
        }
        for (u32 at=first;at<last;at+=r.width())
            box(rollX(at,first,span),53,1,110,modulo(at,Beat)?Raised:Line);
        for (int i=0;i<t.count;++i) {
            const Point& pt=t.points[i];
            if (pt.time>=last) break;
            if (main?!pt.attack():!r.shown(pt)) continue;
            const bool focus=!main && r.focus==i;
            const Ink c=focus?White:!main && r.marked[i]?Mint:pt.fresh?Red:color(s->active);
            if (!pt.attack()) {
                if (pt.time<first) continue;
                int x=rollX(pt.time,first,span);
                int height=cc?1+(pt.b*108)/127:4;
                box(x,165-height,minU(3,472-x),height,c);
                continue;
            }
            if (pt.a<low || pt.a>=low+18) continue;
            u32 end=r.pair[i]<t.count?t.points[r.pair[i]].time:here+1;
            if (end<=first) continue;
            int x=rollX(pt.time,first,span),edge=rollX(end,first,span);
            int y=156-(pt.a-low)*6;
            box(x,y,edge>x+1?edge-x-1:1,6,c);
            if (!main && r.marked[i]) box(x,y,1,6,Red);
            if (edge>x+4) box(x+1,y+4,((edge-x-3)*pt.b)/127,1,Bg);
        }
        if (t.loop || t.in || t.out) {
            int left=rollX(t.in,first,span),rightX=rollX(t.out?t.out:t.duration,first,span);
            box(left,50,rightX-left,2,t.loop?Mint:Dim);
        }
        box(rollX(here,first,span),51,1,115,main && s->running?Mint:Gold);
        if (main) {
            Track& lane=s->track();
            b.start().num(1+quotient(here,Bar)).ch('.').num(1+modulo(quotient(here,Beat),4))
                .ch('.').num(quotient(modulo(here,Beat),PerTick),3);
            knob(0,"TIME",0,b.data);
            knob(1,"MODE",0,recordMode());
            knob(2,"QUANTIZE",0,lane.quant?division(lane.quant-1):"FREE");
            knob(3,"ZOOM STEPS",4<<r.zoom);
            return;
        }
        if (s->running && pos>=first && pos<last) box(rollX(pos,first,span),52,2,113,Mint);
        knob(0,"TIME / MARK",quotient(r.time,PerTick));
        if (cc) {
            knob(1,"CC",r.cc); knob(2,"GRID",0,r.snap?division(r.grid):"OFF");
            knob(3,"VALUE / SET",r.value);
        } else if (e && !e->attack()) {
            knob(1,"TYPE",0,e->type==0xb0?"CC":e->type==0xc0?"PGM":e->type==0xe0?"BEND":"PRESS");
            knob(2,"DATA 1",e->a);
            int v=e->type==0xe0?(e->b<<7)+e->a-8192:e->type==0xc0||e->type==0xd0?e->a:e->b;
            knob(3,"VALUE",v);
        } else {
            knob(1,"PITCH / LISTEN",0,noteName(r.pitch));
            u32 len=e && r.selected && r.pair[r.focus]<t.count ? t.points[r.pair[r.focus]].time-e->time:r.noteLength();
            knob(2,r.snap?"LENGTH / GRID":"LENGTH / FREE",quotient(len,PerTick),len<PerTick?"<1":0);
            knob(3,"VELOCITY / SET",r.velocity);
        }
    }
