    void sequence() {
        Track& t=s->track();
        Pattern& p=s->pattern();
        int head=s->lanes[s->active].head;
        const int cur=s->dj.paused?(head<p.length?head:p.first()):s->edit.cursor;
        Step& st=p.steps[cur];
        const int rows=(p.length+15)/16, dy=88/rows;
        for (int i=0;i<p.length;++i) {
            const Step& item=p.steps[i];
            int x=9+(i&15)*29,y=47+(i>>4)*dy;
            const int h=dy-4;
            Ink ink=i<p.first() || i>=p.last()?Line:color(s->active);
            box(x,y,25,h,i==cur?White:i%4?Panel:Raised);
            if (i==cur) box(x+2,y+2,21,h-4,Bg);
            if (item.count) {
                unsigned v=0;
                for (int j=0;j<item.count;++j) if (item.tones[j].velocity>v) v=item.tones[j].velocity;
                int level=2+(v*(h-9))/127;
                box(x+4,y+h-4-level,17,level,ink);
                for (int j=0;j<item.count && j<4;++j) box(x+5+j*4,y+4,2,2,Gold);
            }
            if (item.ccOn) box(x+19,y+3,3,3,Red);
            if (item.tie) box(x-3,y+h/2,9,2,Gold);
            if ((s->running || s->dj.paused) && i==head) box(x,y+h,25,3,s->dj.paused?Gold:Mint);
        }
        if (p.loop) {
            box(9+(p.first()&15)*29,42+(p.first()>>4)*dy,5,4,Mint);
            int i=p.last()-1;
            box(29+(i&15)*29,42+(i>>4)*dy,5,4,Mint);
        }
        int voice=s->dj.paused?0:s->edit.tone;
        const Tone* n=voice<st.count?&st.tones[voice]:0;
        if (!st.count) label(10,146,s->edit.through?"LIVE INPUT":"REST",Dim,2);
        for (int i=0;i<st.count;++i) {
            int x=9+i*29;
            const bool focus=i==voice;
            box(x,141,27,22,focus?Gold:Panel);
            label(x+2,148,noteName(st.tones[i].pitch),focus?Bg:White,1);
        }
        knob(0,s->edit.through?"STEP / LIVE":"STEP",cur+1);
        knob(1,"VELOCITY",n?n->velocity:0,n?0:"--");
        knob(2,"GATE %",st.gate?st.gate:t.gate);
        knob(3,"PATTERN",t.patterns.selected+1);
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
