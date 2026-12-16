    void sequence() {
        Track& t=s->track();
        Pattern& p=s->pattern();
        Step& st=s->step();
        const int cur=s->edit.cursor;
        b.start("P").num(t.patterns.selected+1).ch(' ').num(cur+1,2).ch('/').num(p.length,2);
        label(9,65,b.data,color(s->active));
        label(147,65,division(p.rate),White);
        b.start("SW ").num(p.swing);
        label(241,65,b.data,Dim);
        right(470,65,s->edit.through ? "PLAY" : s->edit.automation ? "CC EDIT" : "STEP",Mint);
        for (int i=0;i<Steps;++i) {
            const Step& item=p.steps[i];
            int x=9+(i&15)*29,y=86+(i>>4)*15;
            Ink ink=i>=p.length?Panel:!item.count ? (i%4 ? Raised : Line) : color(s->active);
            box(x,y,26,12,i==cur ? White : ink);
            if (item.count) {
                unsigned v=0;
                for (int j=0;j<item.count;++j) if (item.tones[j].velocity>v) v=item.tones[j].velocity;
                box(x+2,y+2,22,8,Bg);
                box(x+2,y+2,1+(v*21)/127,8,i==cur?White:ink);
            }
            if (item.ccOn) box(x+2,y+2,3,3,Red);
            if (item.tie) box(x-3,y+5,9,2,Gold);
            if (s->running && (s->song.engines&t.source&PatternOnly) && i==s->lanes[s->active].head) box(x,y+10,26,3,Mint);
        }
        const Tone* n=s->edit.tone<st.count ? &st.tones[s->edit.tone] : 0;
        b.start("NOTE ").num(n ? s->edit.tone+1 : 0).ch('/').num(st.count)
            .add("  CHANCE ").num(st.chance).add("%  REP ").num(st.repeat).add("  OFFSET ").num(st.micro);
        label(9,154,b.data,Dim,1);
        right(470,154,st.tie ? "TIE" : !st.count ? "REST" : "NOTE",st.tie ? Gold : Mint,1);
        knob(0,"STEP",cur+1);
        if (s->edit.automation) {
            knob(1,"CC",st.cc,st.ccOn ? 0 : "OFF");
            knob(2,"VALUE",st.value);
        } else {
            knob(1,"VELOCITY",n?n->velocity:0,n?0:"--");
            knob(2,"TICKS",n?n->length:0,n && n->length?0:"GATE");
        }
        knob(3,"GATE %",st.gate?st.gate:t.gate);
    }
    void settings() {
        Project& p=s->song;
        label(9,70,"CLOCK",Mint);
        label(9,97,"USB MIDI",Dim);
        label(9,125,"TEMPO",Dim);
        label(187,70,p.slave?"SLAVE":"INTERNAL");
        label(187,97,s->out.field?"OS NOTES":!s->out.online && !s->out.second.online?"OFFLINE":s->out.link==Host1?"USB HOST":s->inputAvailable?"IN + OUT":"OUTPUT ONLY");
        b.start().num(p.bpm).add(" BPM");
        label(187,125,b.data);
        u8 tx=s->song.sync==2?s->out.second.command:s->out.command;
        right(468,125,tx==0xfa?"TX START":tx==0xfb?"TX CONT":tx==0xfc?"TX STOP":"TX --",tx?Mint:Dim);
        label(9,154,"SHIFT + TURN  BPM   /   SHIFT + RED CLICK  TRANSPORT FOLLOWS CLOCK",Dim,1);
        knob(0,"CLOCK IN",0,p.slave?"ON":"OFF");
        knob(1,"CLOCK OUT",0,p.clockOut?"ON":"OFF");
        knob(2,"TRANSPORT IN",0,p.transportIn?"ON":"OFF");
        knob(3,"TRANSPORT OUT",0,p.transportAuto ? (p.transportOut?"AUTO ON":"AUTO OFF") : p.transportOut?"ON":"OFF");
    }
