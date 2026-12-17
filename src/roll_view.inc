    int rollX(u32 t,u32 begin,u32 span) {
        if (t<=begin) return 40;
        if (t>=begin+span) return 472;
        return 40+quotient((t-begin)*432u,span);
    }
    void pianoRoll() {
        PianoRoll& r=s->roll;
        Take& t=s->track().take;
        bool main=s->page==Recorder;
        const bool seq=s->mode==Sequencer;
        Pattern& p=s->pattern();
        const bool dj=s->dj.paused;
        const bool cc=!main && !dj && r.automation;
        u32 pos=s->players[s->active].time(t,positionOf(s->clock));
        if (seq) {
            Lane& lane=s->lanes[s->active];
            unsigned at=lane.head<p.length?lane.head:p.first();
            pos=at*s->cell();
        }
        const u32 here=dj?minU(pos,LastTime):main?(s->running?minU(pos,LastTime):s->takeTime[s->active]):r.time;
        const u32 span=r.span();
        const u32 first=here<span/2?0:(here-span/2)-modulo(here-span/2,r.width()),last=first+span;
        int pitch=r.pitch;
        if (dj && seq) {
            const Step& step=p.steps[quotient(pos,s->cell())];
            if (step.count) pitch=step.tones[0].pitch;
        } else if (main || dj) {
            r.link(t);
            // Follow the latest sounding or visible onset at the playhead.
            // If it is outside this window, centre the next visible note.
            for (int i=0;i<t.count;++i) {
                const Point& pt=t.points[i];
                if (pt.time>=last) break;
                if (!pt.attack() || (r.pair[i]<t.count && t.points[r.pair[i]].time<=first)) continue;
                pitch=pt.a;
                if (pt.time>=here) break;
            }
        }
        const int low=limit(pitch-9,0,110);
        const Point* e=!seq && !main && r.focus<t.count?&t.points[r.focus]:0;
        label(9,40,cc?"CC EDIT":"PIANO ROLL",Dim,1);
        u32 loopIn=seq?p.in*s->cell():t.in;
        u32 loopOut=seq?(p.out?p.out:p.length)*s->cell():(t.out?t.out:t.duration);
        bool enabled=seq?bool(p.loop):bool(t.loop);
        if (!main || enabled) {
            b.start(enabled?"LOOP ":"OFF ").num(quotient(loopIn,PerTick)).add(" - ")
                .num(quotient(loopOut,PerTick));
            label(123,40,b.data,enabled?Mint:Dim,1);
        }
        if (dj) right(468,40,"KEYS ADVANCE   PLAY RESUMES",Gold,1);
        else if (!main) right(468,40,r.ranging?"RANGE":b.start("SELECTED ").num(r.selected).data,Mint,1);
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
        if (seq) {
            for (int i=0;i<p.length;++i) {
                const Step& st=p.steps[i];
                u32 time=i*s->cell();
                if (time>=last) break;
                int x=rollX(time,first,span);
                if (cc && st.ccOn && time>=first) {
                    int h=1+st.value*108/127;
                    int id=i*Studio::Stride+Voices;
                    box(x,164-h,3,h,r.focus==id?White:r.marked[id]?Mint:Red);
                }
                if (!cc) for (int j=0;j<st.count;++j) {
                    const Tone& n=st.tones[j];
                    if (n.pitch<low || n.pitch>=low+18) continue;
                    u32 end=time+p.ticks(i,j,s->track().gate)*PerTick;
                    if (end<=first) continue;
                    int edge=rollX(end,first,span),y=156-(n.pitch-low)*6;
                    int id=i*Studio::Stride+j;
                    box(x,y,edge>x+1?edge-x-1:1,5,r.focus==id?White:r.marked[id]?Mint:color(s->active));
                    if (r.marked[id]) box(x,y,1,5,Red);
                    if (edge>x+4) box(x+1,y+3,((edge-x-3)*n.velocity)/127,1,Bg);
                }
            }
        } else for (int i=0;i<t.count;++i) {
            const Point& pt=t.points[i];
            if (pt.time>=last) break;
            if (main || dj ? !pt.attack():!r.shown(pt)) continue;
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
        if (!main || enabled) {
            int left=rollX(loopIn,first,span),rightX=rollX(loopOut,first,span);
            box(left,50,rightX-left,2,enabled?Mint:Dim);
        }
        if (!main && r.ranging) box(rollX(r.anchor,first,span),52,1,112,Blue);
        box(rollX(here,first,span),51,dj?3:1,115,main && s->running?Mint:Gold);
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
            if (seq && r.selected && r.focus<Steps*Studio::Stride) {
                int i=r.focus/Studio::Stride,j=r.focus%Studio::Stride;
                if (j<p.steps[i].count) len=p.ticks(i,j,s->track().gate)*PerTick;
            }
            knob(2,r.snap?"LENGTH / GRID":"LENGTH / FREE",quotient(len,PerTick),len<PerTick?"<1":0);
            knob(3,"VELOCITY / SET",r.velocity);
        }
    }
