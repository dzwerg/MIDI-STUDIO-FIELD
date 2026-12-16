    void sequence() {
        Track& t=s->track();
        Pattern& p=s->pattern();
        Step& st=s->step();
        const int cur=s->edit.cursor;
        b.start("P").num(t.patterns.selected+1).add(" STEP ").num(cur+1,2).ch('/').num(p.length,2);
        label(9,65,b.data,color(s->active));
        label(215,65,division(p.rate),White);
        right(470,65,s->edit.through?"LIVE INPUT":"NOTE ENTRY",Mint);
        for (int i=0;i<Steps;++i) {
            const Step& item=p.steps[i];
            int x=9+(i&15)*29,y=84+(i>>4)*13;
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
        if (!st.count) label(10,140,"REST   /   PLAY KEYS TO ADD NOTES",Dim,1);
        for (int i=0;i<st.count;++i) {
            int x=9+i*29;
            const bool focus=i==s->edit.tone;
            box(x,138,27,13,focus?Gold:Panel);
            label(x+2,141,noteName(st.tones[i].pitch),focus?Bg:White,1);
        }
        if (shift) {
            label(10,157,"SHIFT   /   PATTERN SETTINGS",Gold,1);
            patternKnobs();
        } else if (held) {
            label(10,157,"PRESS AND TURN FOR TIMING    /    SYNTH FOR ALL STEP SETTINGS",Gold,1);
            timingKnobs();
        } else {
            label(10,157,"CLICK   INPUT MODE      PREV NOTE       NEXT NOTE       NEXT PATTERN",Dim,1);
            knob(0,"STEP",cur+1);
            knob(1,"VELOCITY",n?n->velocity:0,n?0:"--");
            knob(2,"LENGTH TICKS",n?n->length:0,n && n->length?0:"GATE");
            knob(3,"GATE %",st.gate?st.gate:t.gate);
        }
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
        if (shift) {
            for (int i=0;i<4;++i) knob(i,i==3?"TEMPO / AUTO":"TEMPO",p.bpm);
            return;
        }
        knob(0,"CLOCK IN",0,p.slave?"ON":"OFF");
        knob(1,"CLOCK OUT",0,p.clockOut?"ON":"OFF");
        knob(2,"TRANSPORT IN",0,p.transportIn?"ON":"OFF");
        knob(3,"TRANSPORT OUT",0,p.transportAuto ? (p.transportOut?"AUTO ON":"AUTO OFF") : p.transportOut?"ON":"OFF");
    }
