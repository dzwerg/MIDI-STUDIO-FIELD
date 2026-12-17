// SPDX-License-Identifier: MIT
// One input path for real and synthetic clicks. Check the activation key
// separately in lifecycle(), without trying to drive any other pack.
static const unsigned modeKey[]={45,46,47,0,17,18,19};
static void pressRelease(unsigned k,bool shift=false) {
    if (shift) key(Shift);
    key(k,shift?OP1F_DOWN_SHIFT:OP1F_DOWN,105,shift);
    key(k,OP1F_UP,0,shift);
    if (shift) key(Shift,OP1F_UP);
}
static void gestureMatrix() {
    start();
    test::files.clear();
    test::checkLayout=true;
    unsigned paths=0, knobs=0;
    for (unsigned mode:{Live,Sequencer,Recorder,Arp,Chord,Concert}) {
        for (unsigned t=0;t<Tracks;++t) {
            tap(modeKey[mode]); tap(T1+t); step(0);
            assert(studio.page==mode && studio.mode==mode && studio.active==t);
            if (mode==Sequencer) turn(0,2);
            if (mode==Recorder) turn(0,1);
            step(0);
            for (int edit=0;edit<2;++edit) {
                if (edit) { tap(16); step(0); }
                unsigned base=edit?unsigned(Editor):mode;
                assert(studio.page==base);
                if (edit && studio.musicalRoll()) { turn(0,1); turn(1,2); step(0); }
                if (edit && mode==Live) { tap(Right); step(0); }
                if (edit && mode==Chord) { turn(1,1); step(0); }
                const unsigned cursor=studio.edit.cursor, time=studio.roll.time,
                    section=studio.section, pitch=studio.roll.pitch, voice=studio.chords.index;
                for (int panel=0;panel<7;++panel) {
                    const unsigned keys[]={0,16,20,20,Mixer,Tempo,Help};
                    const unsigned views[]={base,Routing,Projects,Projects,TrackList,Settings,base};
                    bool shift=panel==1 || panel==3;
                    if (panel) pressRelease(keys[panel],shift);
                    step(0);
                    const bool tools=panel==1 && edit && studio.musicalRoll();
                    assert(studio.active==t && studio.mode==mode);
                    assert(studio.page==(tools?unsigned(Editor):views[panel]));
                    assert(studio.setup==tools && studio.help==(panel==6));
                    if (panel==2 || panel==3) assert(studio.contextFiles==shift && !studio.files.confirm);
                    for (int j=0;j<4;++j) {
                        key(Press+j); turn(j,1); key(Press+j,OP1F_UP); tap(Click+j); ++knobs;
                    }
                    tap(Synth); tap(Drum); tap(Tape); tap(Seq);
                    step(0);
                    assert(!studio.router.learn && !studio.chords.learning && !studio.edit.through);
                    assert(!studio.files.confirm && !studio.confirmClear && !studio.dirty());
                    assert(!studio.running && !studio.recording && !studio.dj.paused && test::sent.empty());
                    if (panel) pressRelease(keys[panel],shift);
                    step(0);
                    assert(studio.page==base && !studio.setup && !studio.help && studio.mode==mode);
                    assert(studio.edit.cursor==cursor && studio.roll.time==time && studio.roll.pitch==pitch);
                    assert(studio.section==section && studio.chords.index==voice);
                    ++paths;
                }
                if (edit) { tap(16); step(0); assert(studio.page==mode); }
            }
        }
    }
    test::checkLayout=false;
    assert(paths==336 && knobs==1344);
    std::printf("PASS navigation matrix: %u round trips and %u suppressed press-turn-click sequences\n",paths,knobs);
}
static void modeMatrix() {
    unsigned transitions=0;
    for (unsigned from:{Live,Sequencer,Recorder,Arp,Chord,Concert})
    for (unsigned to:{Live,Sequencer,Recorder,Arp,Chord,Concert}) if (from!=to)
    for (int focus=0;focus<Tracks;++focus) {
        start();
        for (int i=0;i<Tracks;++i) {
            Track& t=studio.song.tracks[i];
            t.source=Together; t.arp.enabled=t.chord.enabled=t.arp.hold=1;
            t.patterns.current().steps[0].put(31+i,111);
            recordedPair(t.take,70+i);
        }
        studio.saved.remember(studio.song);
        tap(T1+focus); tap(modeKey[from]); step(0);
        if (from==Sequencer) { tap(Click); step(0); }
        key(39); key(Mic); tap(Play); step(0);
        assert(studio.running==(from==Sequencer || from==Recorder || from==Concert));
        for (int i=0;i<Tracks;++i) {
            assert(bool(studio.out.refs[i][31+i])==(from==Concert || (i==focus && from==Sequencer)));
            assert(bool(studio.out.refs[i][70+i])==(from==Concert || (i==focus && from==Recorder)));
            if (i==focus) assert(studio.out.pedalOwners[i]);
        }
        tap(modeKey[to]); step(1);
        assert(!studio.running && !studio.dj.paused && !studio.recording && !studio.dirty());
        assert(studio.mode==to && studio.page==to && studio.active==focus);
        for (const Performance& p:studio.performance) assert(!p.size && !p.held && !p.sounding);
        djQuiet();
        test::sent.clear(); key(39,OP1F_UP); key(Mic,OP1F_UP); step(250);
        assert(test::sent.empty());
        ++transitions;
    }
    assert(transitions==120);
    std::puts("PASS 120 directed mode changes with pedal, live keys, old flags, held arps and polyphony");
}

// Resume after a previously sounded note was released by STOP, was gated
// off by the mixer, or began before LOOP IN. Its FIFO end must not steal
// the repeated pitch that really is sounding now.
static void repeatedRelease() {
    for (int path=0;path<6;++path) {
        start();
        Take& a=studio.track().take;
        recordedPair(a,67,0,60000);
        recordedPair(a,67,36000,60000);
        if (path==2) { a.loop=1; a.in=12000; a.out=96000; }
        if (path==5) studio.track().mode=Mono;
        if (path==1) performanceMode(NoSource);
        else tap(47);
        tap(Play); step(0);
        if (path!=2) step(50);
        if (path==0) { tap(Stop); step(0); shifted(Play); }
        if (path==1) setSource(0,TakeOnly);
        if (path==3) { tap(Mixer); tap(Click); tap(Click); tap(Mixer); }
        if (path==4) { tap(Play); tap(Play); }
        step(0); test::sent.clear();
        step(100);
        assert(studio.out.refs[0][67] && sent(packet(0x90,67,99)));
        step(100);
        assert(studio.out.refs[0][67] && !sent(packet(0x80,67,82)));
        step(150);
        assert(!studio.out.refs[0][67] && nSent(packet(0x80,67,82))==1);
        tap(Stop); step(0); djQuiet();
    }
}
static void syncRecording() {
    start();
    tap(47); tap(Tempo); tap(Click); tap(Click+2); tap(Tempo);
    tap(Rec); step(0);
    assert(studio.song.slave && studio.song.transportIn && studio.recording);
    inject(0xfa); inject(0x90,55,107); step(0);
    assert(studio.recording && studio.track().take.count==1);
    for (int i=0;i<24;++i) inject(0xf8);
    inject(0x80,55,29); inject(0xfc); step(0);
    const Take& t=studio.track().take;
    assert(!studio.recording && !studio.running && t.count==2);
    assert(t.points[1].time==Beat && t.points[1].b==29 && test::sent.empty());
    inject(0xfa); step(0);
    assert(sent(packet(0x90,55,107)));
    for (int i=0;i<24;++i) inject(0xf8);
    inject(0xfc); step(0);
    assert(test::sent.size()==2 && sent(packet(0x80,55,29)));
    // A track change during step capture can move input, never start another pattern.
    start(); tap(46); step(0);
    studio.song.tracks[0].patterns.current().steps[0].put(44,100,900);
    studio.song.tracks[1].patterns.current().steps[1].put(45,99,900);
    tap(Play); tap(Rec); step(0);
    assert(studio.out.refs[0][44] && studio.running && studio.recording);
    tap(T2); step(150);
    assert(!studio.running && studio.recording && studio.stepRecording && studio.recordMask==2);
    assert(!studio.out.refs[0][44] && !sent(packet(0x91,45,99)));
    tap(Stop); step(0); djQuiet();
    std::puts("PASS transport transitions: repeated pitches after gates, loop and resume, REC with external FA/F8/FC");
}
