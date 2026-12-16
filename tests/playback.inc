static void setSource(unsigned n,unsigned target) {
    const unsigned change=studio.song.tracks[n].source^target;
    for (unsigned j=0;j<2;++j) if (change&(1u<<j)) {
        const unsigned k=j?3:1;
        key(Press+k);
        key(T1+n); key(T1+n,OP1F_UP);
        key(Press+k,OP1F_UP);
        key(Click+k); key(Click+k,OP1F_UP);
    }
    step(0);
    assert(studio.song.tracks[n].source==target);
}
static void sourceTests() {
    start(); key(Seq); key(Tape); step(0);
    for (int i=0;i<Tracks;++i) {
        Track& t=studio.song.tracks[i];
        assert(t.source==Together);
        t.patterns.current().steps[0].put(40+i,90);
        t.take.insert(Point{0,0x90,u8(70+i),80,0});
        t.take.insert(Point{12000,0x80,u8(70+i),53,0});
        t.take.duration=12000;
        setSource(i,i);
        assert(t.source==i && t.mode==Poly && test::textIs(sourceName(i)));
    }
    key(Play); step(0);
    for (int i=0;i<Tracks;++i) {
        assert(sent(packet(0x90+i,40+i,90))==bool(i&1));
        assert(sent(packet(0x90+i,70+i,80))==bool(i&2));
    }
    key(39); step(0);
    assert(sent(packet(0x90,53,100))); // OFF only affects the two playback engines
    key(39,OP1F_UP); step(0);
    setSource(3,TakeOnly); // BOTH -> REC; release pattern now, preserve take
    assert(sent(packet(0x83,43,64)) && !sent(packet(0x83,73,53)) && studio.out.refs[3][73]);
    step(50);
    assert(sent(packet(0x82,72,53)) && sent(packet(0x83,73,53)));
    setSource(2,NoSource);
    assert(studio.song.tracks[2].source==NoSource && studio.running);
    key(Stop); step(0);
    for (int i=0;i<Tracks;++i) studio.chooseSource(i,TakeOnly);
    test::sent.clear(); key(Play); step(0);
    assert(test::sent.size()==4);
    for(int i=0;i<Tracks;++i) assert(test::sent[i]==packet(0x90+i,70+i,80));
    step(50); assert(test::sent.size()==8);
    key(Stop); key(47); key(Cut); step(0); assert(studio.track().take.count==2);
    key(Cut); step(0);
    assert(!studio.track().take.count && studio.pattern().steps[0].count==1);
    key(T2); key(46); key(Cut); step(0); assert(studio.pattern().steps[0].count==1);
    key(Cut); key(46,OP1F_UP); step(0);
    assert(!studio.pattern().steps[0].count && studio.track().take.count==2);
    key(Lift,OP1F_DOWN_SHIFT,127,true); step(0);
    assert(studio.pattern().steps[0].count==1 && studio.track().take.count==2);
    start();
    setSource(0,NoSource);
    key(Rec); key(39); step(0); step(25); key(39,OP1F_UP); key(Stop); step(0);
    assert(studio.track().take.count==2);
    test::sent.clear(); key(Play); step(0); step(25); assert(test::sent.empty());
    key(Stop); step(0); setSource(0,TakeOnly); key(Play); step(0);
    assert(sent(packet(0x90,53,100))); step(25); assert(sent(packet(0x80,53,64)));
    // Two independent owners of the same note must not cut each other off.
    start(); key(Seq); key(Tape); studio.step().put(60,77);
    studio.track().take.insert(Point{0,0x90,60,101,0});
    studio.track().take.insert(Point{24000,0x80,60,71,0});
    key(Play); step(0); assert(studio.out.refs[0][60]==2);
    setSource(0,TakeOnly); assert(studio.out.refs[0][60]==1 && test::sent.size()==1);
    step(100); assert(sent(packet(0x80,60,71)));
    std::puts("PASS source: OFF/SEQ/TAKE/BOTH, isolated takes, 4 tracks, switches and independent clear");
}
static void transportTests() {
    start();
    studio.clockOption(0,true);
    studio.clockOption(3,true);
    studio.start(false);
    step(0);
    for (int i=0;i<96;++i) studio.realtime(0xf8);
    step(751);
    assert(!studio.running && nSent(packet(0xfc))==1);
    studio.clockOption(0,false);
    studio.clockOption(1,true);
    studio.start(true);
    step(20);
    assert(studio.running && !sent(packet(0xf8)) && sent(packet(0xfb)));
    step(1);
    assert(nSent(packet(0xf8))==1);

    // Leave room for STOP but not for all channel resets.
    start();
    studio.clockOption(1,true);
    studio.start(false);
    step(0);
    for (int i=0;i<Port::Capacity-1;++i) studio.out.cc(0,1,1);
    studio.stop(false,true);
    assert(studio.out.dropped && studio.out.pending);
    step(0);
    assert(test::sent.at(1)==packet(0xfc) && sent(packet(0xb0,123,0)));

    start();
    key(Tempo); key(Click+1); step(0);
    assert(studio.song.clockOut && studio.song.transportOut && test::textIs("AUTO ON"));
    key(Play); step(0);
    assert(test::sent.size()==1 && test::sent[0]==0x0000fa0fu && test::textIs("TX START"));
    step(250); step(250);
    assert(test::sent.size()==25 && nSent(0xf80f)==24);
    key(Stop); step(0); assert(test::sent.back()==0xfc0f && test::textIs("TX STOP"));
    key(Play,OP1F_DOWN_SHIFT,127,true); step(0);
    assert(test::sent.back()==0xfb0f && test::textIs("TX CONT") && studio.clock.position==960);
    step(21); key(Stop); step(0); assert(nSent(0xfc0f)==2 && nSent(0xf80f)==25);
    test::sent.clear(); key(Click+3); key(Play); step(100); key(Stop); step(0);
    assert(!studio.song.transportOut && studio.song.clockOut && nSent(0xf80f)==4);
    assert(!sent(0xfa0f) && !sent(0xfc0f));
    test::sent.clear();
    key(Click+3); key(Click+1); key(Play); step(100); key(Stop); step(0);
    assert(!studio.song.clockOut && studio.song.transportOut && test::sent.size()==2);
    assert(test::sent[0]==0xfa0f && test::sent[1]==0xfc0f);
    key(Click+3,OP1F_DOWN_SHIFT,127,true); step(0); assert(test::textIs("AUTO OFF"));
    key(Click+1); key(Click+2); step(0);
    assert(studio.song.transportIn && !studio.song.transportOut);
    test::sent.clear(); inject(0xfa); step(0); assert(studio.running);
    inject(0xfc); step(0); assert(test::sent.empty() && !studio.running);
    key(Click+2); step(0); assert(studio.song.transportOut);
    test::busy=true; key(Play); step(0); key(Stop); step(0);
    assert(test::sent.empty()); test::busy=false; step(0);
    assert(test::sent.size()==2 && test::sent[0]==0xfa0f && test::sent[1]==0xfc0f);
    std::puts("PASS transport: USB FA/FB/FC, 24 PPQN, auto and manual routes, slave echo, busy queue");
}
