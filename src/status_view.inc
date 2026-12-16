    const char* title() const {
        static const char* const names[]={"LIVE PLAY","SEQUENCER","RECORDER","PIANO ROLL",
            "ARPEGGIATOR","CHORD MODE","PERFORMANCE","PROJECTS","CLOCK","TRACKS","MIDI ROUTING"};
        if (s->setup) {
            if (s->page==Live) return "LIVE SETUP";
            if (s->page==Sequencer) return "SEQ SETUP";
            if (s->page==Recorder) return "REC SETUP";
            if (s->page==Arp) return "ARP SETUP";
            if (s->page==Editor) return "EDIT TOOLS";
        }
        if (s->page==Projects && s->midiFiles.visible) return "MIDI FILES";
        return names[s->page];
    }
    const char* portName(const Track& t) const {
        const Port& p=s->out.bus(t.address());
        return !p.online?"OFF":p.field?"OS":t.bus?"H2":p.link==Host1?"H1":"USB";
    }
    void header() {
        Project& p=s->song;
        Track& t=s->track();
        const bool seq=s->sources(s->active)&PatternOnly,takes=s->sources(s->active)&TakeOnly;
        box(0,0,480,224,Bg);
        box(8,5,16,16,s->page<=Projects?White:Gray);
        label(13,10,s->page<=Projects?b.start().num(1+s->page).data:s->page==Settings?"C":"T",Bg,1);
        label(29,6,title());
        if (s->dirty()) label(175,6,"*",Gold);
        b.start("T").num(s->active+1).add(" CH").num(1+t.channel,2);
        label(193,6,b.data,color(s->active));
        label(287,6,portName(t),s->out.bus(t.address()).online?Mint:Red);
        label(337,6,s->running?"PLAY":"STOP",s->running?Mint:Dim);
        right(444,6,b.start().num(p.bpm).data);
        label(450,12,"BPM",Dim,1);
        box(8,26,94,20,seq?Mint:Panel);
        label(13,29,seq?"SEQ ON":"SEQ OFF",seq?Bg:Dim);
        box(106,26,117,20,takes?Mint:Panel);
        label(111,29,takes?"TAKES ON":"TAKES OFF",takes?Bg:Dim);
        box(227,26,49,20,s->recording?Red:Panel);
        label(234,29,s->recording?"REC":s->armed(s->active)?"ARM":"---",
              s->recording?Bg:s->armed(s->active)?Red:Dim);
        label(284,27,p.slave?"CLOCK IN":p.clockOut?"CLOCK OUT":"INTERNAL",p.slave?Gold:White,1);
        label(284,38,p.transportIn?"TRANS IN":p.transportOut?"TRANS OUT":"TRANS OFF",Dim,1);
        for (int i=0;i<Tracks;++i) {
            const Track& lane=p.tracks[i];
            int x=344+32*i;
            bool selected=s->active==i;
            box(x,26,30,20,selected?color(i):Panel);
            unsigned fg=selected?Bg:color(i);
            label(x+3,28,b.start("T").num(i+1).data,fg,1);
            label(x+20,28,!lane.enabled?"-":lane.mute?"M":lane.solo?"S":s->armed(i)?"R":"",fg,1);
            label(x+3,38,sourceName(s->sources(i)),fg,1);
        }
        if (s->help) {
            label(9,51,"HELP",Gold,1);
            const bool action=s->message.n && !due(s->now,s->toastEnd);
            label(49,51,action?s->message.data:"SPEECH BUBBLE OR DRUM TO CLOSE",action?Gold:Dim,1);
            right(470,51,Version,Dim,1);
        } else {
            const bool toast=s->message.n && !due(s->now,s->toastEnd);
            label(9,51,toast?s->message.data:s->page==TrackList?"T1-4 SELECT   /   DRUM BACK":
                  s->page==Settings?"DRUM BACK   /   SHIFT + TURN TEMPO":
                  s->setup?"DRUM BACK   /   MIXER TRACKS":
                  s->page==Projects?(s->midiFiles.visible?"DRUM PROJECTS   /   BLUE RESCAN":"SYNTH MIDI FILES   /   MIXER TRACKS"):
                  s->page==Chord?"RED LEARN   /   DRUM CANCEL":
                  s->page==Routing?"SYNTH CC MAP   /   MIXER TRACKS":"SYNTH SETUP   /   MIXER TRACKS",toast?Gold:Dim,1);
            label(299,51,s->arpeggiates(s->active)?"ARP":"",Mint,1);
            label(325,51,s->harmonizes(s->active)?"CHORD":"",Mint,1);
            label(361,51,!t.route.local?"NO KEYS":!s->audible(s->active)?"MUTED":"",Red,1);
            right(470,51,s->dirty()?"* UNSAVED":"HELP",s->dirty()?Gold:Dim,1);
        }
        box(8,61,464,1,Line);
    }
    void concert() {
        Track& t=s->track();
        label(12,82,sourceName(t.source),Mint,3);
        label(12,124,t.arp.enabled?"ARP":"---",Blue);
        label(94,124,t.chord.enabled?"CHORD":"-----",Gold);
        label(12,157,"PLAY SELECTED SOURCES   /   MIXER FOR ALL TRACKS",Dim,1);
        trackControls();
    }
    void tracks() {
        static const int x[]={9,47,85,134,181,228,275,322,369,416};
        static const char* const titles[]={"TRK","CH","PORT","MUTE","SOLO","ARM","SEQ","TAKE","ARP","CHORD"};
        for (int j=0;j<10;++j) label(x[j]+3,66,titles[j],Dim,1);
        for (int i=0;i<Tracks;++i) {
            const Track& t=s->song.tracks[i];
            int y=77+i*22;
            bool selected=s->active==i;
            box(8,y,464,20,selected?Raised:Panel);
            box(8,y,32,20,selected?color(i):Panel);
            label(12,y+3,b.start("T").num(i+1).data,selected?Bg:color(i));
            label(x[1],y+3,b.start().num(t.channel+1,2).data,White);
            label(x[2],y+3,t.bus?"B":"A",s->out.bus(t.address()).online?Mint:Red);
            label(x[2]+15,y+7,portName(t),Dim,1);
            const bool flags[]={bool(t.mute),bool(t.solo),s->armed(i),bool(t.source&PatternOnly),
                bool(t.source&TakeOnly),bool(t.arp.enabled),bool(t.chord.enabled)};
            for (int j=0;j<7;++j) {
                Ink ink=j==0 || j==2?Red:j==1?Gold:Mint;
                if ((j==3 || j==4) && !(s->sources(i) & (j==3?PatternOnly:TakeOnly))) ink=Gray;
                label(x[j+3]+4,y+3,flags[j]?"ON":"--",flags[j]?ink:Line);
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
