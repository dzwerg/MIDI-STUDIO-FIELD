// Member functions of Studio. Opening an overview never changes a sound source.
    void back() {
        message.n=0;
        if (help) { help=false; return; }
        if (chords.learning) { chords.learning=false; return; }
        if (router.learn) { router.learn=0; return; }
        if (setup) { setup=false; clear(residue); return; }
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
