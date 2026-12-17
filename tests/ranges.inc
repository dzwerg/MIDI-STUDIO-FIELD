// SPDX-License-Identifier: MIT
// Loop bounds are half-open in source coordinates. The transport starts at zero.
static void rollBoundaries() {
    start();
    tap(47); tap(16); turn(2,3); tap(Click+3); step(0);
    Take& a=studio.track().take;
    assert(a.count==2 && a.duration==Beat && a.points[0].a==60);
    turn(0,1); tap(45); tap(Cut); step(0);
    assert(studio.page==Editor && a.count==4 && a.in==30000 && !a.loop);
    assert(a.points[1].release() && a.points[2].attack() && a.points[1].time==30000);
    validPairs(a,studio.roll);
    tool(Undo); assert(a.count==2 && a.in==30000);
    tool(Redo); assert(a.count==4);
    turn(0,2); tap(46); tap(47); step(0);
    assert(a.loop && a.out==90000);
    tap(Play); step(0); step(250);
    assert((attacks()==std::vector<int>{60,60}));
    tap(Stop); step(0); test::sent.clear();
    tap(Click+1); step(0); assert(sent(packet(0x90,60,100)));
    step(180); assert(sent(packet(0x80,60,64)));
    tap(47); turn(0,-3); tool(SelectRange); tap(Right); tool(SelectRange);
    assert(studio.roll.selected==2);
    turn(1,2); step(0);
    assert(a.points[0].a==62 && a.points[2].a==62);
    tap(T2); tap(39); step(0);
    tap(T1); tool(Undo); assert(a.points[0].a==60 && studio.song.tracks[1].take.count==2);
    tap(T2); tool(Undo); assert(!studio.track().take.count);
    tap(T1); tool(Redo); assert(a.points[0].a==62);
    // Moving a cursor without marking leaves the existing notes alone.
    turn(0,1); turn(1,3); turn(2,2); turn(3,5); step(0);
    assert(a.points[0].a==62 && a.points[0].b==100 && a.points[1].time==30000);
}
static void rangeTests() {
    rollBoundaries();
    start();
    Track& t=studio.track();
    Pattern& p=studio.pattern();
    p.resize(4); p.in=1; p.out=3;
    Take& a=t.take;
    a.duration=Beat;
    for (int i=0;i<4;++i) {
        p.steps[i].put(50+i,91);
        a.insert(Point{u32(i*30000),0x90,u8(70+i),83,0});
        a.insert(Point{u32(i*30000+29000),0x80,u8(70+i),61,0});
    }
    a.loop=1; a.in=30000; a.out=90000;
    tap(46); tap(Play); step(0); step(125); step(125);
    assert((attacks()==std::vector<int>{51,52,51}));
    tap(Stop); step(0); test::sent.clear();
    p.loop=0;
    tap(Play); step(0); step(500); step(500);
    assert((attacks()==std::vector<int>{50,51,52,53}) && studio.lanes[0].finished);
    tap(Stop); tap(47); step(0); test::sent.clear();
    tap(Play); step(0); step(125); step(125);
    assert((attacks()==std::vector<int>{71,72,71}) && studio.players[0].base==60000);
    tap(Stop); step(0);
    t.recMode=Loop; t.bars=32; t.quant=3;
    tap(Rec); key(39); step(0); step(260);
    key(39,OP1F_UP); tap(Stop); step(0);
    assert(a.count==12 && a.duration==Beat && a.loop && a.in==30000 && a.out==90000);
    for (int i=0;i<a.count;++i) if (a.points[i].a==53)
        assert(a.points[i].time>=a.in && a.points[i].time<=a.out && !a.points[i].fresh);
    tap(T2); step(0);
    assert(studio.track().recMode==Overdub && !studio.track().quant && studio.track().bars==4);
    tap(T1); tap(18); step(0); test::sent.clear();
    Shape& s=t.chord.current();
    s.inversion=1; s.octave=1; s.transpose=-2; s.velocity=81;
    tap(39); step(0);
    assert((attacks()==std::vector<int>{75,67,70}) && sent(packet(0x90,75,81)));
    test::sent.clear(); tap(45); tap(39); step(0);
    assert((attacks()==std::vector<int>{53}) && sent(packet(0x90,53,100)));
    DiskWorkspace& w=*workspace();
    u32 n=w.encode(studio.song,studio.song.name,0,1);
    assert(n && w.decode(n,0)==Valid);
    Track& back=w.staged.tracks[0];
    assert(back.take.count==12 && back.take.in==30000 && back.take.out==90000);
    assert(back.recMode==Loop && back.quant==3 && back.bars==32 && w.staged.tracks[1].bars==4);
    assert(back.chord.current().inversion==1 && back.chord.current().octave==1 &&
           back.chord.current().velocity==81 && back.chord.current().transpose==-2);
    const Pattern& q=back.patterns.current();
    assert(!q.loop && q.in==1 && q.out==3);
    p.out=p.in; assert(!w.encode(studio.song,studio.song.name,0,1));
    p.out=3; a.in=a.out; assert(!w.encode(studio.song,studio.song.name,0,1));
    std::puts("PASS MSFP 7: per-track recording, inversions, pattern and capture loops, one-shot playback");
}
