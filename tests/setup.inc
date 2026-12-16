static void expectGuide() {
    tap(Help); step(0);
    assert(studio.help && test::textIs("BLUE") && test::textIs("RED"));
    tap(Drum); step(0);
    assert(!studio.help);
}
static void setupTests() {
    start();
    tap(Synth); turn(0,2); turn(1,80); turn(2,7); turn(3,10); step(0);
    assert(studio.setup && test::textIs("LIVE SETUP"));
    assert(studio.track().channel==2 && studio.track().velocity==80 &&
           studio.track().transpose==7 && studio.song.bpm==130 && test::sent.empty());
    expectGuide(); tap(Drum); step(0);
    key(Shift); step(0); assert(test::textIs("CHANNEL"));
    key(Shift,OP1F_UP); key(Press+1); turn(1,1); key(Press+1,OP1F_UP); tap(Click+1); step(0);
    assert(studio.track().cc[1]==72 && studio.track().mode==Poly);
    tap(46); tap(39); tap(40); step(0);
    assert(test::textIs("F3") && test::textIs("G3") && !studio.song.engines);
    tap(Click+2); step(0); assert(studio.edit.tone==0);
    tap(Click+1); step(0); assert(studio.edit.tone==1);
    tap(Click+3); step(0); assert(studio.track().patterns.selected==1);
    shifted(Click+3); tap(Synth); turn(0,8); turn(2,15); step(0);
    assert(studio.pattern().length==24 && studio.pattern().swing==15);
    expectGuide(); tap(Drop); turn(0,-8); turn(1,-20); turn(2,2); tap(Click); step(0);
    Step& s=studio.step();
    assert(s.micro==-8 && s.chance==80 && s.repeat==3 && s.tie && test::textIs("TIE ON"));
    expectGuide(); tap(Drop); turn(1,74); turn(2,88); step(0);
    assert(s.ccOn && s.cc==74 && s.value==88);
    expectGuide(); tap(Click+3); tap(41); step(0);
    assert(!s.ccOn && s.count==2);
    tap(Drum); step(0); assert(!studio.setup && test::textIs("NOTE ENTRY"));
    tap(17); tap(Synth); turn(0,9); step(0); assert(studio.track().arp.swing==9);
    expectGuide(); tap(Synth); step(0); assert(!studio.setup && !studio.track().arp.enabled);
    start();
    tap(47); turn(0,3); tap(Rec); key(39); step(0); step(25);
    key(39,OP1F_UP); tap(Stop); step(0);
    assert(studio.active==3 && studio.track().take.count==2);
    tap(Synth); turn(0,-1); tap(Click+3); step(0);
    assert(studio.track().route.inLink==1 && test::textIs("REC SETUP"));
    expectGuide(); tap(Drum); tap(Rec); step(0);
    assert(studio.replacing() && test::textIs("REPLACE TAKE T4"));
    tap(Drum); step(0);
    assert(!studio.replacing() && studio.track().take.count==2 && !studio.running);
    tap(Rec); step(0); step(3501); tap(Rec); step(0);
    assert(studio.replacing() && !studio.recording && studio.track().take.count==2);
    tap(T2); step(0); assert(!studio.replacing());
    tap(T4); tap(Rec); step(0); shifted(Rec); step(0);
    assert(studio.song.recMode==Overdub && studio.recording && studio.track().take.count==2);
    tap(Stop); step(0);
    std::puts("PASS setup: Live, step pages, notes, arp, track following, replace protection and cancel");
}
