static int nSent(unsigned word) {
    return int(std::count(test::sent.begin(),test::sent.end(),word));
}
static void inject(unsigned status,unsigned a=0,unsigned b=0) {
    const unsigned p=packet(status,a,b);
    msf_usb_filter(0xa5bd0000u,&p,4);
}
static void polyphony() {
    start(); performanceMode(PatternOnly);
    for (int i=0;i<4;++i) {
        Pattern& p=studio.song.tracks[i].patterns.current();
        p.length=i+1;
        p.rate=4;
        for (int k=0;k<16;++k) assert(p.steps[0].put(48+k,65+k)==k);
        assert(p.steps[0].put(72,10)<0);
    }
    studio.song.clockOut=studio.song.transportOut=1;
    key(Play); step(0);
    assert(test::sent.front()==packet(0xfa));
    assert(test::sent.size()==65);
    for(int t=0;t<4;++t) for(int i=0;i<16;++i)
        assert(sent(packet(0x90+t,48+i,65+i)));
    key(53); step(1); assert(sent(packet(0x90,76,100)));
    key(53,OP1F_UP); step(1); assert(sent(packet(0x80,76,64)));
    for(int i=0;i<498;++i) step(1);
    assert(studio.clock.position==960 && nSent(packet(0xf8))==24);
    assert(nSent(packet(0x90,48,65))==5);
    assert(nSent(packet(0x91,48,65))==3);
    assert(nSent(packet(0x92,48,65))==2);
    assert(nSent(packet(0x93,48,65))==2);
    key(Stop); step(0); assert(sent(packet(0xfc)));
    for(int t=0;t<4;++t) for(int i=0;i<16;++i) {
        assert(!studio.out.refs[t][48+i]);
        assert(nSent(packet(0x90+t,48+i,65+i))==nSent(packet(0x80+t,48+i,64)));
    }
    step(100); key(Play,OP1F_DOWN_SHIFT,127,true); step(0);
    assert(studio.clock.position==960 && sent(packet(0xfb)));
    step(125); assert(studio.clock.position==1200);
}
static void arrange() {
    start();
    key(46); key(16); key(46,OP1F_UP); key(39); key(40); step();
    assert(studio.page==Sequencer && studio.edit.cursor==3 && studio.step().count==2);
    assert(test::textIs("SEQUENCER"));
    key(39,OP1F_UP); key(40,OP1F_UP); key(39); key(39,OP1F_UP); step();
    assert(studio.step().count==1 && studio.step().tones[0].pitch==55);
    key(Lift); key(0,OP1F_TURN,1024); key(Drop); step();
    assert(studio.edit.cursor==4 && studio.step().count==1);
    key(Cut); step(); assert(!studio.step().count);
    key(Lift,OP1F_DOWN_SHIFT,127,true); step(); assert(studio.step().count==1);
    key(Drop,OP1F_DOWN_SHIFT,127,true); step(); assert(!studio.step().count);
    key(0,OP1F_TURN,1024*60,true); key(1,OP1F_TURN,1024,true); step();
    assert(studio.pattern().length==64 && studio.pattern().rate==5);
    key(Cut,OP1F_DOWN_SHIFT,127,true); step();
    assert(studio.track().patterns.selected==1 && studio.pattern().steps[3].count==1);
    key(0,OP1F_TURN,-1024*80,true); step();
    assert(studio.edit.cursor==0 && studio.pattern().length==1);
    key(39); key(39,OP1F_UP); key(2,OP1F_TURN,1024*12); step();
    assert(studio.step().tones[0].length==120);
    key(Synth); key(Drop); key(Drop); key(1,OP1F_TURN,1024*74); key(2,OP1F_TURN,1024*80); step();
    assert(studio.step().ccOn && studio.step().cc==74 && studio.step().value==80);
    key(Play); step(0); assert(sent(packet(0xb0,74,80)));
    key(45); step(); assert(studio.page==Live);
}
static void groove() {
    start(); key(46);
    Pattern& p=studio.pattern();
    p.length=4;
    p.steps[0].put(60,77,30); p.steps[0].repeat=3;
    p.steps[1].put(61,88); p.steps[1].chance=0;
    p.steps[2].put(62,99); p.steps[2].micro=-20;
    p.steps[3].tie=1;
    p.swing=30;
    key(Play); step(0);
    assert(sent(packet(0x90,60,77)));
    step(16); assert(sent(packet(0x80,60,64)));
    step(180); assert(nSent(packet(0x90,60,77))==3 && !sent(packet(0x90,61,88)));
    step(30); assert(sent(packet(0x90,62,99))); // onset at tick 432
    step(240); assert(!sent(packet(0x80,62,64))); // tie holds through step four
    step(34); assert(sent(packet(0x80,62,64)));
}
static void syncUsb() {
    reset(); step(); test::stock.clear();
    inject(0xfa); assert(test::stock.size()==1);
    start();
    key(Tempo); key(Click); key(Click+2); step();
    assert(studio.page==Settings && studio.song.slave && studio.song.transportIn);
    assert(!studio.song.clockOut && !studio.song.transportOut);
    test::stock.clear();
    const unsigned other[]={0x527df004u,packet(0xfa),packet(0xf8),packet(0x90,60,100)|16,0x0000f705};
    msf_usb_filter(0xa5bd0000u,other,sizeof other);
    step(0); assert(studio.running && studio.clock.position==40);
    assert(test::stock.size()==3 && test::stock[0]==other[0] && test::stock[2]==other[4]);
    for (int i=1;i<24;++i) inject(0xf8);
    step(); assert(studio.clock.position==960 && !sent(packet(0xf8)) && !sent(packet(0xfa)));
    inject(0xfc); step(); assert(!studio.running);
    inject(0xfb); step(); assert(studio.running && studio.clock.position==960);
    step(751); assert(!studio.running);
    test::rx=false; start(); key(Tempo); key(Click); step();
    assert(!studio.song.slave && test::textIs("OUTPUT ONLY"));
    test::rx=true;
}
static void sequenceTests() {
    polyphony(); arrange(); groove(); syncUsb();
    Clock c;
    c.rewind(0xfffffff0);
    for(unsigned i=1;i<=360000;++i) c.advance(0xfffffff0u+i,137);
    assert(c.position==6u*137u*PPQ);
    std::puts("PASS sequencer: 4x16 notes, loops, history, microtiming, USB sync and rollover");
}
