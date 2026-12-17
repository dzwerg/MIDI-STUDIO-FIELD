// SPDX-License-Identifier: MIT
static void djQuiet() {
    assert(!studio.dj.down);
    for (auto v:studio.dj.held) assert(!v);
    for (const auto& c:studio.out.refs) for (auto n:c) assert(!n);
    for (const auto& c:studio.out.second.refs) for (auto n:c) assert(!n);
    for (auto owners:studio.out.pedalOwners) assert(!owners);
}
static void djNote(Take& a,u32 at,u32 end,int note,int velocity) {
    a.insert(Point{at,0x90,u8(note),u8(velocity),0});
    a.insert(Point{end,0x80,u8(note),64,0});
}
static void djPattern() {
    start(); tap(46); step(0);
    Track& t=studio.track();
    Pattern& p=studio.pattern(); p.resize(8); p.in=1; p.out=7;
    p.steps[0].put(42,87); p.steps[1].put(55,106); p.steps[7].put(47,120);
    p.steps[2].ccOn=1; p.steps[2].cc=88; p.steps[2].value=73;
    Step& s=p.steps[3]; s.put(60,91); s.put(64,78); s.put(67,54);
    s.ccOn=1; s.cc=1; s.value=55; s.chance=0; s.repeat=4;
    p.steps[5].put(64,109); p.steps[5].put(71,12);
    t.mode=Mono; t.velocity=123;
    t.route.low=5; t.route.high=12;
    t.chord.enabled=t.arp.enabled=1;
    studio.song.tracks[1].route.layer=1;
    tap(Play); step(0); step(9);
    assert(studio.running && studio.out.refs[0][55] && test::textIs("PLAY"));
    u32 frozen=studio.clock.position;
    tap(Play); step(0);
    assert(!studio.running && studio.dj.paused && test::textIs("DJ") && sent(packet(0x80,55,64)));
    step(1750); assert(studio.clock.position==frozen && studio.dj.paused);
    test::sent.clear();
    key(53,OP1F_DOWN,2); step(0);
    assert((attacks()==std::vector<int>{60,64,67}));
    assert(sent(packet(0x90,60,91)) && sent(packet(0x90,64,78)) && sent(packet(0x90,67,54)));
    assert(sent(packet(0xb0,1,55)) && !sent(packet(0xb0,88,73)) && attacks(1).empty());
    assert(studio.lanes[0].head==3 && studio.lanes[0].index==4 && !studio.lanes[0].repeats);
    assert(studio.clock.position==480 && studio.edit.cursor==3);
    key(53); step(400); assert(attacks().size()==3 && studio.out.refs[0][64]==1);
    key(39); step(0);
    assert(studio.lanes[0].head==5 && studio.out.refs[0][64]==2 && studio.out.refs[0][71]);
    assert(sent(packet(0x90,64,109)) && sent(packet(0x90,71,12)));
    test::sent.clear();
    key(53,OP1F_UP); step(0);
    assert(test::sent.size()==2 && sent(packet(0x80,60,64)) && sent(packet(0x80,67,64)));
    assert(!sent(packet(0x80,64,64)) && studio.out.refs[0][64]==1);
    key(39,OP1F_UP); step(0); djQuiet();
    assert(sent(packet(0x80,64,64)) && sent(packet(0x80,71,64)));
    test::sent.clear(); key(40); step(0);
    assert((attacks()==std::vector<int>{55}) && studio.lanes[0].head==1);
    tap(Play); step(0);
    assert(studio.running && !studio.dj.paused && sent(packet(0x80,55,64)));
    key(40,OP1F_UP); step(124); assert(attacks().size()==1 && !sent(packet(0xb0,88,73)));
    step(1); assert(sent(packet(0xb0,88,73))); // the automatic rest retains its CC
    step(374); assert(attacks().size()==1);
    step(1); assert((attacks()==std::vector<int>{55,64})); // automatic mono and chance
    tap(Play); step(0); key(41); step(0);
    assert(studio.dj.paused && studio.out.refs[0][55]);
    tap(Stop); step(0); djQuiet();
    assert(!studio.running && !studio.dj.paused && !studio.hasPosition && !studio.clock.position);
    key(41,OP1F_UP); tap(Play); step(0); assert(studio.lanes[0].head==1 && studio.out.refs[0][55]);
    tap(Stop); step(0); djQuiet();
    assert(p.steps[0].count==1 && p.steps[3].count==3 && p.steps[5].count==2);
}
static void djCapture() {
    start(); tap(47); step(0);
    Track& tr=studio.track(); Take& a=tr.take;
    a.duration=2*Beat;
    djNote(a,0,5000,44,74);
    djNote(a,30123,83000,62,81); djNote(a,30123,37000,65,112);
    a.insert(Point{22000,0xb0,73,61,0});
    a.insert(Point{30123,0xe0,5,96,0});
    djNote(a,60123,90123,62,75);
    djNote(a,120123,146123,71,117);
    const auto count=a.count;
    tap(16); tap(Play); step(0); step(16); tap(Play); step(0);
    assert(studio.page==Editor && studio.dj.paused && test::textIs("DJ"));
    test::sent.clear();
    key(39,OP1F_DOWN,1); step(0);
    assert((attacks()==std::vector<int>{62,65}) && test::sent.size()==2);
    assert(sent(packet(0x90,62,81)) && sent(packet(0x90,65,112)) && a.count==count);
    assert(positionOf(studio.clock)==30123 && studio.players[0].next==6 && studio.roll.time==30123);
    step(900); assert(studio.out.refs[0][65]);
    tap(Play); step(0); key(39,OP1F_UP); step(124);
    assert(studio.running && !studio.dj.paused && attacks().size()==2);
    step(1); assert(sent(packet(0x90,62,75)) && studio.out.refs[0][62]);
    step(100); assert(studio.out.refs[0][62]); // old note's end at 83000
    step(25); djQuiet();
    tap(Play); step(0); key(42); step(0);
    assert(studio.dj.done && studio.out.refs[0][71] && sent(packet(0x90,71,117)));
    key(42,OP1F_UP); step(0); djQuiet();
    assert(!studio.dj.paused && !studio.running && a.count==count && !studio.dirty());
    test::sent.clear(); tap(16); tap(39); step(0);
    assert((attacks()==std::vector<int>{53})); // ordinary live keyboard after the final release
    a.loop=1; a.in=25000; a.out=100000;
    tap(Play); tap(Play); step(0); test::sent.clear();
    key(41); step(0); key(40); step(0);
    assert(studio.out.refs[0][62]==2 && studio.out.refs[0][65]==1);
    key(40,OP1F_UP); step(0); assert(studio.out.refs[0][62]==1 && studio.out.refs[0][65]==1);
    key(41,OP1F_UP); step(0); djQuiet();
    key(42); step(0);
    assert((attacks()==std::vector<int>{62,65,62,62,65}));
    assert(positionOf(studio.clock)==5123 && !studio.dj.done);
    tap(T2); step(0); djQuiet();
    assert(!studio.dj.paused && !studio.running && studio.active==1 && a.count==count);
    key(42,OP1F_UP); step(0);
}
static void djTransition() {
    start(); tap(46); tap(16); step(0);
    Pattern& p=studio.pattern(); p.resize(4);
    p.steps[0].put(56,110); p.steps[0].repeat=2;
    p.steps[2].put(72,101); p.steps[2].micro=-10; p.steps[2].ccOn=1;
    p.steps[2].cc=64; p.steps[2].value=127;
    studio.clockOption(1,true);
    tap(Play); step(0); step(20); tap(Play); step(0);
    assert(studio.dj.paused && test::textIs("DJ") && studio.lanes[0].repeats==1);
    u32 frozen=studio.clock.position;
    step(900); tap(Play); step(0);
    assert(studio.clock.position==frozen && nSent(packet(0xfa))==1 && nSent(packet(0xfb))==1 && nSent(packet(0xfc))==1);
    step(42); assert(nSent(packet(0x90,56,110))==1);
    step(1); assert(nSent(packet(0x90,56,110))==2);
    tap(Play); step(0); key(39); step(0);
    assert(studio.clock.position==456 && studio.out.pedalOwners[0] && studio.out.refs[0][72]);
    assert(studio.lanes[0].head==2 && !p.steps[0].find(56) && p.steps[0].count==1);
    test::sent.clear(); tap(Play); step(0);
    assert(sent(packet(0xb0,64,0)) && sent(packet(0x80,72,64)) && !sent(packet(0xf8)));
    step(20); assert(nSent(packet(0xf8))==1);
    key(39,OP1F_UP); tap(Play); step(0);
    test::busy=true; key(53); step(0); assert(studio.out.queued());
    test::sent.clear(); tap(Stop); step(0);
    test::busy=false; step(0);
    assert(attacks().empty() && !studio.out.queued()); djQuiet();
    tap(Play); step(0); tap(Play); step(0); key(40); step(0);
    assert(studio.out.refs[0][72]);
    tap(16); tap(45); step(0); djQuiet(); assert(studio.mode==Live && !studio.dj.paused);
    start(); tap(46); step(0);
    studio.pattern().loop=0;
    studio.pattern().steps[3].put(47,96);
    tap(Play); tap(Play); step(0);
    tap(39); step(0); assert(sent(packet(0x90,47,96)) && sent(packet(0x80,47,64)));
    djQuiet(); assert(!studio.dj.paused && !studio.running);
    start(); tap(47); tap(Play); tap(Play); tap(39); step(0);
    assert(!studio.dj.paused && !studio.running && attacks().empty());
    start(); tap(46); step(0);
    studio.clockOption(0,true); studio.clockOption(2,true);
    studio.pattern().steps[1].put(66,90); studio.pattern().steps[2].put(73,98);
    inject(0xfa); step(0); tap(Play); step(0); key(39); step(0);
    for (int i=0;i<30;++i) inject(0xf8);
    step(0); assert(studio.dj.paused && studio.clock.position==240);
    inject(0xfb); step(0); for (int i=0;i<5;++i) inject(0xf8);
    step(0); assert(attacks().size()==1); inject(0xf8); step(0);
    assert((attacks()==std::vector<int>{66,73}));
    inject(0xfc); step(0); djQuiet();
}
static void manualStress() {
    start(); tap(47); step(0);
    test::checkLayout=true;
    Take& a=studio.track().take;
    a.duration=2*Beat;
    a.loop=1;
    const unsigned keys[]={39,13,40,14,41,15,42,28,32,29,22,30,31,23,48,24,49,25,50,51,26,52,27,53};
    for (int p=0;p<128;++p) djNote(a,Beat,Beat+4000,p,64+(p%64));
    tap(Play); tap(Play); step(0);
    for (unsigned k:keys) { key(k); step(0); }
    assert(attacks().size()==Keys*128 && !studio.out.failed() && !studio.out.queued());
    for (auto v:studio.out.refs[0]) assert(v==Keys);
    for (int i=0;i<Keys-1;++i) {
        key(keys[i],OP1F_UP); step(0);
        for (auto v:studio.out.refs[0]) assert(v==Keys-i-1);
    }
    shifted(Stop); step(0); djQuiet();
    assert(sent(packet(0xb0,123,0)) && !studio.dj.paused && test::textIs("PANIC"));
    key(keys[Keys-1],OP1F_UP); step(0);
    tap(46); step(0);
    Pattern& p=studio.pattern(); p.steps[1].put(61,56);
    tap(Play); tap(Play); step(0); key(39); step(0);
    assert(studio.dj.paused && test::textIs("DJ"));
    tap(16); step(0); tap(Play); step(0); tap(Play); step(0);
    assert(studio.dj.paused && test::textIs("DJ"));
    key(41); step(0); tap(Rec); step(0); djQuiet();
    assert(!studio.dj.paused && studio.recording);
    tap(Stop); step(0);
    test::checkLayout=false;
    test::visibleText.clear();
}
static void djTests() {
    djPattern(); djCapture(); djTransition(); manualStress();
    std::puts("PASS DJ: overlapping chords, same pitch, fractional position, one-shot, loops, rests, timing, USB clock, pedal and stop");
}
