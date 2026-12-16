// Member functions of Studio. Opening an overview never changes a sound source.
    void back() {
        message.n=0;
        if (help) { help=false; return; }
        if (chords.learning) { chords.learning=false; return; }
        if (router.learn) { router.learn=0; return; }
        if (setup) { setup=false; section=0; clear(residue); return; }
        if (page==Projects && midiFiles.visible) { toggleMidiFiles(); return; }
        if (page==Routing && router.tab!=Channels) { router.tab=Channels; return; }
        if (page==TrackList || page==Settings) { enter(returnPage); return; }
        if (page!=Live) enter(Live);
    }
    void trackTurn(int k,int d) {
        Track& t=track();
        if (k==0) routeChannel(t.channel+d);
        if (k==1) routeBus(d>0);
        if (k==2) chooseSource(active,limit(t.source+d,NoSource,Together));
        if (k==3) {
            int state=t.arp.enabled+2*t.chord.enabled;
            int next=limit(state+d,0,3);
            if ((next^state)&1) arpAction(Click);
            if ((next^state)&2) toggleChord();
        }
    }
    void trackClick(int k) {
        if (k==0) select(active,true,0);
        if (k==1) select(active,false,1);
        if (k==2) toggleArm(active);
        if (k==3) {
            if (recording) { toast("FINISH REC FIRST"); return; }
            song.manualArm=0;
            toast("REC FOLLOWS TRACK");
        }
    }

    void openSetup() {
        if (page==Routing) { router.tab=router.tab==Channels?Controllers:Channels; router.learn=0; return; }
        if (page==Projects) { toggleMidiFiles(); return; }
        if (page==Settings || page==TrackList) { back(); return; }
        if (page!=Live && page!=Sequencer && page!=Recorder && page!=Arp) return;
        setup=!setup; section=0; clear(residue);
        message.n=0;
    }
    void setupTurn(int k,int d) {
        if (page==Live) liveTurn(k,d,true,0);
        if (page==Sequencer) seqTurn(k,d,section==0,section==1?1u<<k:0);
        if (page==Recorder) recTurn(k,d);
        if (page==Arp) arpTurn(k,d,true);
    }
    bool setupAction(int k,bool shift) {
        if (page==Sequencer && !shift && (k==Lift || k==Drop)) {
            section=(section+(k==Drop?1:2))%3;
            clear(residue); message.n=0;
            return true;
        }
        if (k<Click || k>=Click+4) return false;
        if (page==Live) {
            if (k==Click) routeBus(!track().bus);
            if (k==Click+1) track().mode=track().mode==Drums?Poly:track().mode+1;
            if (k==Click+2) track().route.local^=1;
            if (k==Click+3) back();
        }
        if (page==Sequencer) {
            if (k==Click && section==1) { snapshot(); step().tie^=1; }
            if (k==Click+3 && section==2) { snapshot(); step().ccOn^=1; }
            if (k==Click+3 && section!=2) { ++section; clear(residue); }
        }
        if (page==Recorder && k==Click+3) {
            if (recording) toast("FINISH REC FIRST");
            else cycleInput();
        }
        if (page==Arp && k==Click+3) back();
        return true;
    }
