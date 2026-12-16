    int rollX(u32 t,u32 begin,u32 span) {
        if (t<=begin) return 40;
        if (t>=begin+span) return 472;
        return 40+quotient((t-begin)*432u,span);
    }
    void pianoRoll() {
        PianoRoll& r=s->roll;
        Take& t=s->track().take;
        const u32 first=r.start(),span=r.span(),last=first+span;
        const int low=limit(int(r.pitch)-5,0,116);
        const Point* e=r.focus<t.count?&t.points[r.focus]:0;
        const char* const types[]={"OFF","NOTE","KEY AT","CC","PGM","PRESS","BEND","RT"};
        b.start("BAR ").num(1+quotient(r.time,Bar)).ch('.').num(1+modulo(quotient(r.time,Beat),4))
            .add("  TICK ").num(quotient(modulo(r.time,Beat),PerTick));
        label(9,65,b.data,White,1);
        label(156,65,division(r.grid),Gold,1);
        b.start().num(4<<r.zoom).add(" STEPS");
        label(204,65,b.data,Dim,1);
        label(277,65,r.automation?"CC EDIT":e?types[(e->type>>4)&7]:"NEW NOTE",color(s->active),1);
        b.start("SEL ").num(r.selected).ch('/').num(t.count);
        right(469,65,b.data,Mint,1);
        box(8,78,464,88,Panel);
        for (int i=0;i<12;++i) {
            int p=low+i,y=157-7*i;
            if (r.automation) {
                if (i%3==0) label(12,y,b.start().num(i*11).data,Dim,1);
                if (i%3==0) box(40,y,432,1,Raised);
            } else {
                const bool dark=(0x54a>>modulo(p,12))&1;
                box(9,y,27,6,p==r.pitch?Gold:dark?Line:Gray);
                if (p==r.pitch || !modulo(p,12)) label(12,y,b.start().num(p).data,Bg,1);
                if (dark) box(40,y,432,7,Bg);
            }
        }
        for (u32 at=first;at<last;at+=r.width())
            box(rollX(at,first,span),78,1,88,modulo(at,Beat)?Raised:Line);
        for (int i=0;i<t.count;++i) {
            const Point& pt=t.points[i];
            if (pt.time>=last) break;
            if (!r.shown(pt)) continue;
            const bool focus=r.focus==i;
            const Ink c=focus?White:r.marked[i]?Mint:color(s->active);
            if (!pt.attack()) {
                if (pt.time<first) continue;
                int x=rollX(pt.time,first,span);
                int height=r.automation?1+(pt.b*81)/127:4;
                box(x,165-height,minU(3,472-x),height,c);
                continue;
            }
            if (pt.a<low || pt.a>=low+12 || r.pair[i]>=t.count) continue;
            u32 end=t.points[r.pair[i]].time;
            if (end<=first) continue;
            int x=rollX(pt.time,first,span),edge=rollX(end,first,span);
            int y=157-(pt.a-low)*7;
            box(x,y,edge>x+1?edge-x-1:1,6,c);
            if (r.marked[i]) box(x,y,1,6,Red);
            if (edge>x+4) box(x+1,y+4,((edge-x-3)*pt.b)/127,1,Bg);
        }
        box(rollX(r.time,first,span),76,1,92,Gold);
        if (s->running) {
            u32 pos=s->players[s->active].time(t,positionOf(s->clock));
            if (pos>=first && pos<last) box(rollX(pos,first,span),77,2,90,Mint);
        }
        if (shift) {
            knob(0,"CURSOR TICK",quotient(r.time,PerTick));
            knob(1,"CURSOR NOTE",0,noteName(r.pitch));
            knob(2,"TRANSPOSE",0,r.automation?"--":noteName(r.pitch));
            knob(3,"ZOOM STEPS",4<<r.zoom);
            return;
        }
        if (held&1) knob(0,"GRID",0,division(r.grid));
        else knob(0,e && e->attack()?"NOTE / SELECT":"EVENT",r.focus+1,e?0:"--");
        knob(1,held&2?"FINE START":"START TICK",quotient(r.time,PerTick));
        if (e && e->attack() && r.pair[r.focus]<t.count) {
            u32 len=t.points[r.pair[r.focus]].time-e->time;
            knob(2,held&4?"FINE LENGTH":"LENGTH TICKS",quotient(len,PerTick),len<PerTick?"<1":0);
            knob(3,"VELOCITY",e->b);
        } else if (e) {
            knob(2,e->type==0xb0?"CC":"DATA 1",e->a);
            int v=e->type==0xe0?(e->b<<7)+e->a-8192:e->type==0xc0||e->type==0xd0?e->a:e->b;
            knob(3,(held&8) && e->type==0xe0?"FINE BEND":"VALUE",v);
        } else {
            knob(2,r.automation?"CC":"PITCH",r.automation?r.cc:r.pitch);
            knob(3,r.automation?"VALUE":"VELOCITY",r.automation?r.value:r.velocity);
        }
    }
