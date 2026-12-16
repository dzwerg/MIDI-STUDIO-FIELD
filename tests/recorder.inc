static void freeTake() {
    start();
    key(47); key(Rec); step(0);
    assert(studio.recording && studio.page==Recorder && test::textIs("RECORDER"));
    step(37);
    key(39,OP1F_DOWN,91); step(0);
    step(43); key(40,OP1F_DOWN,74); step(0);
    step(17); key(39,OP1F_UP); step(0);
    step(41); key(Rec); step(0); // closes the still held note
    Take& t=studio.track().take;
    assert(!studio.recording && studio.running && t.count==4);
    assert(t.points[0].a==53 && t.points[0].b==91 && t.points[0].time==37*240);
    assert(t.points[1].time==80*240 && t.points[2].time==97*240);
    assert(t.points[3].a==55 && t.points[3].release() && t.points[3].time==138*240);
    key(Stop); step(0); test::sent.clear();
    key(Play); step(0); step(36); assert(!sent(packet(0x90,53,91)));
    step(1); assert(sent(packet(0x90,53,91))); step(101);
    assert(sent(packet(0x80,53,64)));
    assert(sent(packet(0x80,55,64)));
    key(Stop); step(0); key(Rec,OP1F_DOWN_SHIFT,127,true); step(0);
    step(19); key(41); step(0); step(58); key(41,OP1F_UP); key(Stop); step(0);
    assert(t.count==6 && t.points[0].time==19*240);
    for (unsigned i=1;i<t.count;++i) assert(t.points[i-1].time<=t.points[i].time);
    key(Synth); key(0,OP1F_TURN,-1024); key(2,OP1F_TURN,5120); key(Rec); step(0);
    assert(studio.replacing() && t.count==6 && !studio.recording);
    key(Rec); step(0);
    assert(studio.track().recMode==Replace && t.count==0);
    step(85); key(39); step(0); step(121); key(39,OP1F_UP); key(Stop); step(0);
    assert(t.count==2 && t.points[0].time==30000 && t.points[1].time==60000);
}
static void externalTake() {
    start();
    performanceMode(TakeOnly);
    studio.song.manualArm=1;
    for (int i=0;i<4;++i) studio.song.tracks[i].arm=1;
    key(Rec); step(0); test::sent.clear();
    for (int i=0;i<4;++i) {
        inject(0x90+i,42+i,73);
        inject(0xb0+i,64,127);
        inject(0xc0+i,9);
        inject(0xd0+i,52);
        inject(0xa0+i,42+i,11);
        inject(0xe0+i,4,70);
    }
    step(52); for(int i=0;i<4;++i) inject(0x80+i,42+i,29);
    step(0);
    assert(test::sent.empty()); // no unintended thru
    key(Stop); step(0);
    for (int i=0;i<4;++i) {
        Take& t=studio.song.tracks[i].take;
        assert(t.count==8 && t.points[6].b==29 && t.points[7].pedal() && !t.points[7].b);
        assert(t.points[2].type==0xc0 && t.points[3].type==0xd0);
    }
    key(Play); step(0); step(52);
    for(int i=0;i<4;++i) {
        assert(sent(packet(0xc0+i,9)) && sent(packet(0xd0+i,52)));
        assert(sent(packet(0xa0+i,42+i,11)) && sent(packet(0xe0+i,4,70)));
        assert(sent(packet(0x80+i,42+i,29)) && sent(packet(0xb0+i,64,0)));
    }
}
static void loopTake() {
    start();
    studio.track().recMode=Loop; studio.track().bars=1;
    key(Rec); step(0); step(10); key(39); step(0);
    for (int i=0;i<4;++i) step(490);
    step(40);
    Take& t=studio.track().take;
    assert(studio.players[0].base==Bar && t.count==3);
    assert(t.points[0].time==0 && t.points[0].fresh);
    assert(t.points[2].time==Bar && t.points[2].release());
    key(39,OP1F_UP); key(Stop); step(0);
    assert(t.count==4 && !t.points[0].fresh && t.points[2].release());
    key(Play); step(0);
    for (int i=0;i<21;++i) step(200);
    assert(studio.players[0].base==2*Bar);
    key(Stop); step(0); assert(!studio.out.refs[0][53]);
}
static void reserveOff() {
    static Take t;
    Capture c={};
    t.reset();
    for(int i=0;i<Events-2;++i) assert(c.write(t,Point{unsigned(i),0xb0,1,1,0},0));
    assert(c.write(t,Point{5000,0x90,73,66,0},0));
    assert(!c.write(t,Point{5500,0x90,72,70,0},0));
    c.finish(t,6000);
    assert(t.count==Events && t.points[Events-1].release() && t.points[Events-1].a==73);
    start(); studio.track().recMode=StepRecord; key(Rec); step(0);
    key(39); key(40); key(39,OP1F_UP); step(0); assert(!studio.edit.cursor);
    key(40,OP1F_UP); step(0);
    assert(studio.edit.cursor==1 && studio.pattern().steps[0].count==2 && !studio.track().take.count);
}
static void recorderTests() {
    freeTake(); externalTake(); loopTake(); reserveOff();
    start();
    studio.track().transpose=7;
    key(Rec); key(39); step(0); step(87);
    key(39,OP1F_UP); key(Stop); step(0);
    assert(studio.track().take.points[0].a==53);
    test::sent.clear(); key(Play); step(0);
    assert(sent(packet(0x90,60,100)) && !sent(packet(0x90,67,100)));
    std::puts("PASS recorder: free timing, overdub, replace, MIDI in, step, loop and saturation");
}
