// UI specification sections 3-6 and 21. Drive the real input/frame callbacks.
static void controllerDefault() {
    start();
    assert(!studio.song.engines && !studio.running && !studio.recording);
    assert(test::textIs("SEQ OFF") && test::textIs("TAKES OFF"));
    studio.step().put(44,110);
    tap(T3); tap(39); step(0);
    assert(!studio.running && sent(packet(0x92,53,100)) && sent(packet(0x82,53,64)));
    tap(Rec); key(40); step(0);
    assert(studio.recording && studio.recordMask==4 && !studio.song.engines);
    step(60); key(40,OP1F_UP); tap(Stop); step(0);
    assert(!studio.recording && !studio.running && studio.song.engines==TakeOnly);
    assert(studio.track().take.count==2 && !studio.song.tracks[0].take.count);
    assert(!sent(packet(0xb2,123,0)) && !sent(packet(0xb2,120,0)));
    test::sent.clear(); tap(Play); step(0);
    assert(test::sent.size()==1 && sent(packet(0x92,55,100)));
    step(60);
    assert(test::sent.size()==2 && sent(packet(0x82,55,64)));
    tap(Stop); step(0); assert(test::sent.size()==2);
    shifted(Stop); step(0);
    assert(sent(packet(0xb2,120,0)) && sent(packet(0xb2,123,0)));
}
static void globalSwitch() {
    start();
    for (int i=0;i<Tracks;++i) {
        Track& t=studio.song.tracks[i];
        Pattern& p=t.patterns.current();
        p.length=1;
        Step& st=p.steps[0];
        st.put(40+i,90); st.ccOn=1; st.cc=72; st.value=87; st.repeat=4;
        t.take.insert(Point{0,0x90,u8(70+i),80,0});
        t.take.insert(Point{2*Beat,0x80,u8(70+i),60,0});
        t.take.duration=2*Beat;
    }
    tap(Seq); tap(Tape); tap(Play); key(39); step(0);
    assert(studio.song.engines==Together && studio.page==Live);
    for (int i=0;i<Tracks;++i) {
        assert(studio.out.refs[i][40+i] && studio.out.refs[i][70+i]);
        assert(sent(packet(0xb0+i,72,87)) && studio.lanes[i].repeats);
    }
    test::sent.clear(); tap(Seq); step(0);
    assert(studio.running && studio.song.engines==TakeOnly && studio.out.refs[0][53]);
    assert(test::sent.size()==4);
    for (int i=0;i<Tracks;++i) {
        assert(!studio.out.refs[i][40+i] && studio.out.refs[i][70+i]);
        assert(!studio.lanes[i].repeats && sent(packet(0x80+i,40+i,64)));
    }
    test::sent.clear();
    for (unsigned k:{45u,46u,47u,16u,17u,18u,19u,20u,unsigned(Tempo)}) {
        tap(k); step(12);
        assert(studio.running && studio.song.engines==TakeOnly && !studio.recording);
        assert(test::textIs("SEQ OFF") && test::textIs("TAKES ON"));
    }
    step(250); assert(test::sent.empty());
    tap(Tape); step(0);
    assert(test::sent.size()==4 && studio.out.refs[0][53]);
    for (int i=0;i<Tracks;++i) assert(!studio.out.refs[i][70+i]);
    key(39,OP1F_UP); tap(Stop); step(0);
    assert(!studio.out.refs[0][53] && studio.step().repeat==4 && studio.step().ccOn);
    test::sent.clear();
    studio.clockOption(1,true);
    tap(Play); step(250);
    assert(nSent(packet(0xf8))==12 && test::sent.size()==13);
    tap(Stop); step(0);
}
static void pendingSteps() {
    start(); test::busy=true;
    Step& s=studio.step();
    s.put(60,100); s.repeat=4; s.ccOn=1; s.cc=1; s.value=123;
    tap(Seq); tap(Play); step(0); step(65); key(39); step(0);
    assert(studio.out.queued() && test::sent.empty());
    tap(Seq); step(0); test::busy=false; step(50);
    assert(test::sent.size()==1 && sent(packet(0x90,53,100)));
    key(39,OP1F_UP); tap(Stop); step(0);
    assert(test::sent.size()==2 && sent(packet(0x80,53,64)));
    start(); test::busy=true;
    studio.step().put(53,100);
    tap(Seq); tap(Play); key(39); tap(Seq); step(0);
    assert(studio.out.refs[0][53]==1);
    test::busy=false; step(0);
    assert(test::sent.size()==1 && sent(packet(0x90,53,100)));
    key(39,OP1F_UP); step(0); assert(nSent(packet(0x80,53,64))==1);
}
static void independentArp() {
    start();
    studio.step().put(42,80);
    tap(17); tap(Click); key(39); tap(Seq); tap(Play); step(0);
    assert(studio.performance[0].sounding && studio.out.refs[0][42]);
    test::sent.clear(); tap(Seq); step(0);
    assert(studio.performance[0].sounding && studio.running && !studio.out.refs[0][42]);
    step(250); assert(sent(packet(0x90,53,100)) && !sent(packet(0x90,42,80)));
    chord(); test::frame.page=nullptr; step();
    assert(!studio.running && !studio.out.refs[0][53] && !studio.performance[0].size);
}
static void engineFiles() {
    start(); test::files.clear();
    tap(Tape); tap(T3); step(0); studio.toggleArm(0);
    fileOpRun(SaveSong);
    fileOpRun(NewSong);
    assert(!studio.song.engines && !studio.song.manualArm);
    fileOpRun(LoadSong);
    assert(studio.song.engines==TakeOnly && studio.song.manualArm);
    DiskWorkspace& w=*workspace();
    u32 n=w.encode(studio.song,studio.song.name,0,1);
    assert(n>HeaderSize+2+Tracks*Banks);
    w.data[n-1]=128;
    putLE(w.data+20,checksum(w.data,n));
    assert(w.decode(n,0)==Damaged);
    n-=Tracks*Banks;
    w.data[4]=5; putLE(w.data+8,n); putLE(w.data+20,checksum(w.data,n));
    assert(w.decode(n,0)==Valid && w.staged.engines==TakeOnly && w.staged.manualArm);
    assert(w.staged.tracks[0].chord.current().reference==60);
    w.data[n-2]=4;
    putLE(w.data+20,checksum(w.data,n));
    assert(w.decode(n,0)==Damaged);
    n-=2;
    w.data[4]=4; putLE(w.data+8,n); putLE(w.data+20,checksum(w.data,n));
    assert(w.decode(n,0)==Valid && w.staged.engines==Together && w.staged.manualArm);
}
static void playbackBackpressure() {
    // An unsent pedal press must not leave an orphan CC64=0 on the wire.
    start(); test::busy=true;
    Step& s=studio.step();
    s.ccOn=1; s.cc=64; s.value=127;
    tap(Seq); tap(Play); step(0); tap(Seq); step(0);
    test::busy=false; step(0);
    assert(test::sent.empty() && !studio.out.pedalOwners[0]);

    // The same switch after delivery owes exactly one pedal-up.
    start();
    studio.step().ccOn=1; studio.step().cc=64; studio.step().value=127;
    tap(Seq); tap(Play); step(0); test::busy=true;
    tap(Seq); step(0); test::busy=false; step(0);
    assert(test::sent.size()==2 && nSent(packet(0xb0,64,0))==1);

    // Per-track gates must not discard the other track's pending attack or CC.
    start(); test::busy=true;
    for (unsigned i=0;i<2;++i) {
        Step& st=studio.song.tracks[i].patterns.current().steps[0];
        st.put(64,101); st.ccOn=1; st.cc=72; st.value=87;
    }
    tap(Seq); tap(Play); step(0);
    studio.chooseSource(0,TakeOnly);
    test::busy=false; step(0);
    assert(test::sent.size()==2 && sent(packet(0x91,64,101)) && sent(packet(0xb1,72,87)));
    tap(Stop); step(0);
    assert(test::sent.size()==3 && sent(packet(0x81,64,64)));

    // Two pending owners of the same pitch, turned off one after the other.
    start(); test::busy=true; studio.step().put(60,90);
    Take& a=studio.track().take;
    a.insert(Point{0,0x90,60,95,0}); a.insert(Point{Beat,0x80,60,64,0}); a.duration=Beat;
    tap(Seq); tap(Tape); tap(Play); step(0);
    tap(Seq); step(0); tap(Tape); step(0);
    test::busy=false; step(0);
    assert(test::sent.empty() && !studio.out.refs[0][60]);

    // A bend return already owed to the device survives cancelling the take.
    start();
    Take& b=studio.track().take;
    b.insert(Point{0,0xe0,0,85,0}); b.insert(Point{Beat/2,0xe0,0,64,0}); b.duration=Beat;
    tap(Tape); tap(Play); step(0);
    test::busy=true; step(260); tap(Tape); step(0); test::busy=false; step(0);
    assert(test::sent.size()==2 && sent(packet(0xe0,0,64)));

    // STOP also retires any unsent key attacks, without the Panic CC batch.
    start(); test::busy=true; key(39); step(0); tap(Stop); step(0);
    test::busy=false; step(0);
    assert(test::sent.empty() && !studio.out.refs[0][53]);
}
static void switchClockWhilePlaying() {
    start();
    studio.step().put(60,96,960);
    tap(Seq); tap(Play); key(39); step(25);
    test::sent.clear();
    const u32 before=studio.clock.position;
    studio.clockOption(0,true);
    inject(0xf8); step(0);
    assert(studio.running && studio.clock.position==before+Pulse);
    assert(studio.out.refs[0][53] && studio.out.refs[0][60]);
    studio.clockOption(0,false); step(30);
    assert(studio.running && studio.clock.position>before+Pulse && test::sent.empty());
    key(39,OP1F_UP); tap(Stop); step(0);
    assert(test::sent.size()==2);
}
// Play a four-part session using only panel gestures. Freeze frame time
// during navigation so a single unintended output packet fails the test.
static void panelSession() {
    start(); test::files.clear();
    tap(46); tap(39); tap(Seq); tap(45);
    tap(T2); tap(Rec); key(40); step(0);
    step(100); key(40,OP1F_UP); tap(Stop); step(0);
    assert(studio.song.engines==Together && studio.song.tracks[1].take.count==2);
    tap(T3); tap(17); tap(Click); tap(18); tap(Click); tap(45);
    key(41); tap(T4); key(28); tap(Play); step(0);
    assert(studio.out.refs[0][53] && studio.out.refs[1][55] &&
           studio.performance[2].sounding && studio.out.refs[3][60]);
    test::sent.clear();
    tap(Seq); step(0);
    assert(test::sent.size()==1 && sent(packet(0x80,53,64)));
    test::sent.clear();
    for (unsigned page:{45u,46u,47u,16u,17u,18u,19u,20u,unsigned(Tempo),unsigned(Mixer)}) {
        tap(page); step(0);
        const int view=studio.page;
        assert(studio.song.engines==TakeOnly && studio.running && !studio.recording);
        if (page!=20 && page!=Tempo && page!=Mixer) { tap(Synth); step(0); }
        tap(Help); tap(Seq); step(0);
        assert(studio.help && studio.page==view && test::textIs("SEQ ON"));
        tap(Seq); tap(Drum); step(0);
        assert(!studio.help && studio.page==view && test::textIs("SEQ OFF"));
        assert(studio.out.refs[1][55] && studio.performance[2].sounding && studio.out.refs[3][60]);
        assert(test::sent.empty());
    }
    tap(Tape); step(0);
    assert(test::sent.size()==1 && sent(packet(0x81,55,64)) && studio.performance[2].sounding);
    test::sent.clear();
    tap(Stop); step(0);
    assert(!studio.running && test::sent.size()==2 && sent(packet(0x83,60,64)));
    for (const auto& channel:studio.out.refs) for (u16 refs:channel) assert(!refs);
    test::sent.clear(); key(Shift); tap(Stop); key(Shift,OP1F_UP); step(0);
    for (int i=0;i<Tracks;++i)
        assert(sent(packet(0xb0+i,120,0)) && sent(packet(0xb0+i,123,0)));
    key(41,OP1F_UP); key(28,OP1F_UP); step(0);
    tap(20); tap(Click+3); step(0);
    assert(test::textIs("SAVE VERIFIED") && !studio.dirty());
    start(); tap(20); turn(1,1); tap(Click+3); step(0);
    assert(!studio.dirty() && !studio.song.engines && !studio.running);
    assert(studio.song.tracks[0].patterns.current().steps[0].count==1 &&
           studio.song.tracks[1].take.count==2 && studio.song.tracks[2].arp.enabled &&
           studio.song.tracks[2].chord.enabled);
    test::files.clear();
    std::puts("PASS panel session: pattern, recorder, chord/arp and live, all pages, STOP and Shift+STOP");
}
static void engineTests() {
    panelSession();
    playbackBackpressure(); switchClockWhilePlaying();
    controllerDefault(); globalSwitch(); pendingSteps(); independentArp(); engineFiles();
    std::puts("PASS engines: controller start, Seq/Tape, shared notes, queues, clock, panic, MSFP 4/5/6");
}
