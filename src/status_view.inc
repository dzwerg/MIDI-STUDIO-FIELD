    const char* title() const {
        static const char* const names[]={"LIVE PLAY","SEQUENCER","RECORDER","EDIT",
            "ARPEGGIATOR","CHORD MODE","PERFORMANCE","PROJECTS","CLOCK","MIXER","MIDI SETUP"};
        static const char* const editors[]={"LIVE EDIT","SEQ EDIT","REC EDIT","EDIT","ARP EDIT","CHORD EDIT","PERFORM EDIT"};
        if (s->setup) return "EDIT TOOLS";
        if (s->page==Editor) return editors[s->mode];
        if (s->page==Routing && s->router.tab==s->midiSetup()) return "MIDI FILES";
        if (s->page==Routing && s->router.tab>=4) return s->mode==Sequencer?"SEQ SETUP":"REC SETUP";
        if (s->page==Projects && s->contextFiles) {
            static const char* const files[]={"CC FILES","SEQ FILES","REC FILES","","ARP FILES","CHORD FILES","PERFORM FILES"};
            return files[s->mode];
        }
        return names[s->page];
    }
    const char* portName(const Track& t) const {
        const Port& p=s->out.bus(t.address());
        return !p.online?"OFF":p.field?"OS":t.bus?"H2":p.link==Host1?"H1":"USB";
    }
    void header() {
        Track& t=s->track();
        box(0,0,480,224,Bg);
        box(8,6,36,23,color(s->active));
        label(14,10,b.start("T").num(s->active+1).data,Bg);
        label(54,10,title());
        if (s->dirty()) label(219,10,"*",Gold);
        if (s->help) {
            label(257,10,"HELP",Gold);
            right(470,12,Version,Dim,1);
        } else {
            if (s->dj.paused) {
                box(403,6,69,23,Gold);
                box(411,11,4,13,Bg); box(419,11,4,13,Bg);
                label(436,10,"DJ",Bg);
            }
            else if (s->recording) {
                if (s->mode==Recorder && !s->armed(s->active)) {
                    for (int i=0;i<Tracks;++i) if (s->armed(i))
                        right(468,10,b.start("REC T").num(i+1).data,Red);
                } else right(468,10,"REC",Red);
            }
            else if (s->running) right(468,10,"PLAY",Mint);
            else if (s->page==Sequencer || s->page==Recorder || (s->page==Editor && (s->mode==Sequencer || s->mode==Recorder)) || s->page==Concert)
                right(468,10,"STOP",Dim);
            if (!s->audible(s->active) || !t.route.local)
                right(394,13,!s->audible(s->active)?"MUTED":"NO KEYS",Red,1);
            else if (s->localPedals[s->active] || s->manualPedals[s->active])
                right(394,13,"SUSTAIN",Gold,1);
        }
        box(8,33,464,1,Line);
    }
    void notice() {
        if (!s->message.n || due(s->now,s->toastEnd) || s->confirmClear || s->replacing() ||
            s->files.confirm) return;
        // Never obscure the notes being entered or the encoder captions.
        box(234,5,238,24,Bg);
        if (s->message.n<=39) right(470,13,s->message.data,Gold,1);
        else { box(8,5,464,24,Bg); label(10,13,s->message.data,Gold,1); }
    }
    void concert() {
        Track& t=s->track();
        const char* const tag[]={"SEQ","TAKE","ARP","CHORD"};
        bool on[]={bool(t.source&PatternOnly),bool(t.source&TakeOnly),bool(t.arp.enabled),bool(t.chord.enabled)};
        for (int j=0;j<4;++j) {
            int x=8+j*117;
            box(x,49,113,80,on[j]?color(j):Panel);
            label(x+12,81,tag[j],on[j]?Bg:Dim,2);
            if (on[j]) box(x+12,110,89,3,Bg);
        }
        label(10,148,t.route.layer?"LAYER":"KEYBOARD",t.route.local?Mint:Red,1);
        right(470,148,s->armed(s->active)?"ARMED":"NOT ARMED",s->armed(s->active)?Red:Dim,1);
        trackControls();
    }
    void trackPattern(const Track& t,int i,int y) {
        const Pattern& p=t.patterns.banks[t.patterns.selected];
        label(49,y+3,b.start("P").num(t.patterns.selected+1).data,color(i));
        // Sixteen columns cover the whole pattern, including long banks.
        int head=s->lanes[i].head;
        bool play=s->running && (s->sources(i)&PatternOnly) && s->audible(i);
        for (int j=0;j<16;++j) {
            unsigned start=(j*p.length+15)/16,end=((j+1)*p.length+15)/16;
            if (start==end) continue;
            bool notes=false,cc=false;
            for (unsigned k=start;k<end;++k) {
                if (p.steps[k].count) notes=true;
                if (p.steps[k].ccOn) cc=true;
            }
            int x=81+4*j;
            box(x,y+(notes?5:12),3,notes?10:3,notes?color(i):cc?Gold:Line);
            if (play && int(start)<=head && head<int(end)) box(x,y+1,3,3,Mint);
        }
    }
    void tracks() {
        label(10,44,s->mode==Concert?"PERFORMANCE SOURCES":"PERFORMANCE SOURCES IN GRAY",Dim,1);
        static const int x[]={9,47,154,199,244,289,334,379,424};
        static const char* const titles[]={"TRK","PATTERN","MUTE","SOLO","ARM","SEQ","TAKE","ARP","CHORD"};
        for (int j=0;j<9;++j) label(x[j]+3,66,titles[j],Dim,1);
        for (int i=0;i<Tracks;++i) {
            const Track& t=s->song.tracks[i];
            int y=77+i*22;
            bool selected=s->active==i;
            box(8,y,464,20,selected?Raised:Panel);
            box(8,y,32,20,selected?color(i):Panel);
            label(12,y+3,b.start("T").num(i+1).data,selected?Bg:color(i));
            trackPattern(t,i,y);
            const bool flags[]={bool(t.mute),bool(t.solo),s->armed(i),bool(t.source&PatternOnly),
                bool(t.source&TakeOnly),bool(t.arp.enabled),bool(t.chord.enabled)};
            for (int j=0;j<7;++j) {
                Ink ink=j==0 || j==2?Red:j==1?Gold:Mint;
                if (j>=3 && s->mode!=Concert) ink=Gray;
                label(x[j+2]+4,y+3,flags[j]?"ON":"--",flags[j]?ink:Line);
            }
        }
        trackControls();
    }
    void trackControls() {
        Track& t=s->track();
        knob(0,"MUTE",0,t.mute?"ON":"OFF");
        knob(1,"SOLO",0,t.solo?"ON":"OFF");
        knob(2,"PLAY / ARM",0,sourceName(t.source));
        knob(3,"ARP+CHORD / AUTO",0,t.arp.enabled?(t.chord.enabled?"BOTH":"ARP"):t.chord.enabled?"CHORD":"OFF");
    }
