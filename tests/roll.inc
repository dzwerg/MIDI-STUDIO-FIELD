static void validPairs(const Take& t,const PianoRoll& r) {
    for (int i=0;i<t.count;++i) {
        const Point& e=t.points[i];
        assert(!e.fresh && e.a<128 && e.b<128);
        if (i) assert(t.points[i-1].time<=e.time);
        if (!e.attack() && !e.release()) continue;
        int j=r.pair[i];
        assert(j<t.count && r.pair[j]==i && e.a==t.points[j].a);
        if (e.attack()) assert(e.time<t.points[j].time && t.points[j].release());
    }
}
static void tool(int which) {
    if (!studio.setup) { shifted(16); step(0); }
    assert(studio.setup);
    if (studio.section!=which) turn(0,which-studio.section);
    tap(Click+3); step(0);
}
static void patternRollTests() {
    start();
    tap(46); turn(0,2); tap(39); tap(41); step(0);
    Pattern& p=studio.pattern();
    Step& s=p.steps[2];
    s.micro=-4; s.chance=69; s.repeat=3; s.tie=1; s.gate=84;
    s.ccOn=1; s.cc=1; s.value=72; p.swing=34;
    s.tones[0].length=s.tones[1].length=720;
    tap(16); step(0);
    assert(studio.page==Editor && studio.mode==Sequencer && test::textIs("SEQ EDIT"));
    assert(studio.roll.time==60000 && studio.roll.pitch==57 && !studio.track().take.count);
    tap(Click); turn(1,-4); step(0); // target voice already exists
    assert(s.tones[0].pitch==53 && s.tones[1].pitch==57 && studio.roll.selected==1);
    tool(SelectChord); turn(1,2); turn(3,-9); turn(2,1); step(0);
    for (int i=0;i<2;++i) {
        assert(s.tones[i].pitch==55+i*4 && s.tones[i].velocity==91 && s.tones[i].length==960);
    }
    assert(s.gate==84 && s.chance==69 && s.micro==-4 && s.repeat==3 && s.tie &&
           s.ccOn && s.cc==1 && s.value==72 && p.swing==34);
    tap(Right); tap(Cut); step(0);
    assert(s.count==2 && s.tones[1].length==240 && p.steps[3].count==2 && p.steps[3].tones[1].length==720);
    tool(Undo); assert(s.tones[1].length==960 && !p.steps[3].count);
    tool(Redo); assert(s.tones[1].length==240 && p.steps[3].count==2);
    tap(Left); tool(SelectChord); shifted(Lift); turn(0,6,true); tap(Drop); step(0);
    Step& b=p.steps[8];
    assert(b.count==2 && b.tones[0].pitch==55 && b.tones[1].pitch==59 && b.chance==69 && b.repeat==3);
    turn(0,1); step(0);
    assert(!b.count && p.steps[9].count==2 && s.ccOn);
    tap(Lift); step(0); assert(!p.steps[9].count && s.count==2);
    tap(T2); tap(Drop); step(0);
    assert(studio.pattern().steps[0].count==2 && !studio.track().take.count);
    tap(T1); tool(Undo);
    assert(studio.pattern().steps[9].count==2 && studio.song.tracks[1].patterns.current().steps[0].count==2);
    tool(SwitchCC); assert(studio.roll.automation && studio.roll.cc==1);
    tap(Click); turn(1,73); turn(3,12); step(0);
    assert(s.cc==74 && s.value==84 && s.tones[0].velocity==91);
    tool(SwitchCC); tool(SelectRange); tap(Right); tool(SelectRange);
    assert(studio.roll.selected==4);
    tool(SnapNotes); assert(!s.micro && s.repeat==3 && s.tie && s.ccOn);
    tool(Deselect); tap(45); turn(0,3); tap(46); tap(47); step(0);
    assert(p.in==2 && p.out==5 && !p.loop && studio.page==Editor);
    tap(47); tap(Click+3); step(0);
    assert(p.loop && p.steps[5].count==1 && !studio.track().take.count);
    tap(16); step(0); assert(studio.page==Sequencer && studio.edit.cursor==2);
    turn(3,1); tap(16); tool(Undo);
    assert(studio.track().patterns.selected==1 && !studio.pattern().steps[2].count && s.count==2);
    // A real preview on the same pattern, including audition and grid-off.
    tap(16); turn(3,-1); tap(16); step(0); test::sent.clear();
    tap(Click+1); step(0); assert(test::sent.size()==1 && (u8(test::sent[0]>>8)&0xf0)==0x90);
    step(190); tap(Click+2); step(0); assert(!studio.roll.snap);
    s.chance=100; test::sent.clear(); tap(Play); step(0);
    assert(sent(packet(0x90,55,91)) && sent(packet(0x90,59,91)) && sent(packet(0xb0,74,84)));
    tap(Stop); step(0);
    for (u16 refs:studio.out.refs[0]) assert(!refs);
    std::puts("PASS pattern roll: original bank, timing and CC, marked edits, split, loops and source history");
}
static void rollTests() {
    patternRollTests();
    start();
    Take& t=studio.track().take;
    PianoRoll& r=studio.roll;
    key(47); key(16); tap(39); tap(40); tap(41); step(0);
    assert(studio.page==Editor && test::textIs("PIANO ROLL") && t.count==6);
    assert(t.points[r.focus].a==57 && r.pair[r.focus]==5 && r.width()==30000);
    validPairs(t,r);
    shifted(Left); tap(Click); turn(0,1); turn(2,2); turn(3,10); step(0);
    Point& p=t.points[r.focus];
    assert(p.a==55 && p.time==30000 && p.b==110 && t.points[r.pair[r.focus]].time==120000);
    assert(t.points[0].a==53 && t.points[1].a==57 && t.points[0].b==100);
    turn(1,2); step(0); assert(t.points[r.focus].a==57);
    validPairs(t,r);
    tool(Undo); step(0); assert(t.points[r.focus].a==55);
    tool(Redo); step(0); assert(t.points[r.focus].a==57);
    turn(0,-1,true); tool(SelectChord); step(0);
    assert(r.selected==2);
    turn(1,7); turn(3,-1); step(0);
    assert(t.points[0].a==60 && t.points[1].a==64 && t.points[0].b==99 && r.selected==2);
    shifted(Lift); turn(0,8,true); key(Drop); step(0);
    assert(t.count==10 && r.selected==2 && t.points[r.focus].time==240000);
    validPairs(t,r);
    tap(Lift); step(0); assert(t.count==6 && r.clip.count==4);
    key(T2); key(Drop); step(0);
    assert(studio.track().take.count==4 && t.count==6);
    tap(Lift); step(0); assert(!studio.track().take.count && t.count==6);
    tool(Undo); step(0); assert(studio.track().take.count==4);
    key(T1); tool(SwitchCC); turn(0,1,true); turn(1,-3); turn(3,27); key(Click+3); step(0);
    assert(r.automation && t.count==7 && t.points[r.focus].type==0xb0);
    assert(t.points[r.focus].a==71 && t.points[r.focus].b==91);
    tap(Click); turn(1,-70); turn(3,60); step(0);
    assert(t.points[r.focus].a==1 && t.points[r.focus].b==127);
    tap(Click+2); turn(0,8); step(0);
    assert(modulo(t.points[r.focus].time,r.width())==1000);
    tap(Click+2); tool(SnapNotes); step(0); assert(!modulo(t.points[r.focus].time,r.width()));
    tool(SwitchCC); shifted(16); turn(3,2); shifted(16); turn(1,120,true); turn(0,40); key(Right); step(0);
    assert(r.zoom==4 && r.pitch==127 && r.start()>0);
    turn(1,-128,true); key(Left); step(0);
    validPairs(t,r);
    start();
    tap(47); tap(16); tap(39); tap(40); key(Play); step(0); assert(studio.out.refs[0][53]);
    step(30); tap(Click); turn(3,3); step(0);
    assert(!studio.out.refs[0][53] && !studio.out.refs[0][55] && studio.running);
    step(150); assert(nSent(packet(0x90,53,100))==2); // one audition, one player attack
    key(Stop); key(Rec); step(0); assert(studio.recording && studio.page==Recorder);
    key(16); step(0); assert(studio.page==Recorder);
    key(Stop); key(16); step(0);
    t.reset(); t.loop=1; t.duration=Bar;
    r.time=Bar-100; r.open(t); key(Click+3); step(0);
    assert(t.count==2 && t.points[1].time==Bar);
    turn(1,1); step(0); assert(t.points[0].time==Bar-100);
    shifted(Lift); key(Right); key(Drop); step(0); assert(t.count==2);
    // Dense takes, zero and top pitches, selection limits and a full clipboard.
    t.reset();
    for (int i=0;i<Events/2;++i) {
        t.insert(Point{u32(i),0x90,u8(i&127),100,0});
        t.insert(Point{u32(i+10000),0x80,u8(i&127),45,0});
    }
    t.duration=15000;
    r.time=0; r.open(t);
    tool(SelectAll); shifted(Lift); key(Drop); step(0);
    assert(t.count==Events && r.selected==Events/2 && r.clip.count==Events);
    assert(!r.change(t,Transpose,1));
    validPairs(t,r);
    tap(Lift); step(0); assert(t.count==0);
    tool(Undo); step(0); assert(t.count==Events);
    validPairs(t,r);
    shifted(16); turn(2,-8); turn(3,10); shifted(16); step(0);
    assert(r.grid==0 && r.span()==64u*Beat);
    start();
    t.insert(Point{0,0xc0,10,0,0}); t.insert(Point{200,0xd0,14,0,0});
    t.insert(Point{300,0xb0,64,127,0}); t.insert(Point{500,0xe0,0,31,0});
    t.duration=1200;
    key(47); key(16); tap(Click); turn(3,5); tap(Click); shifted(Right); tap(Click); turn(3,-2); step(0);
    assert(t.points[0].a==15 && t.points[1].a==12);
    tap(Click); shifted(Right); shifted(Right); tap(Click); turn(3,16); key(Play); step(0); step(6);
    assert(t.points[3].b==47 && sent(packet(0xc0,15)) && sent(packet(0xd0,12)));
    assert(sent(packet(0xb0,64,0)) && sent(packet(0xe0,0,64)));
    std::puts("PASS editor: notes, chords, CC, paired edits, paste, undo/redo, playback, 4096 events");
}

static void editorIsolation() {
    start();
    Take& t=studio.track().take;
    PianoRoll& r=studio.roll;
    // A controller with the same number as a note must not steal pitch focus.
    t.insert(Point{0,0xb0,60,101,0});
    t.insert(Point{0,0x90,60,88,0});
    t.insert(Point{0,0xc0,10,0,0});
    t.insert(Point{Beat,0x80,60,45,0}); t.duration=Beat;
    tap(47); tap(16); step(0);
    assert(r.focus==1 && t.points[r.focus].attack());
    tool(SelectAll); assert(r.selected==3);
    turn(2,1); turn(3,5); step(0);
    assert(t.points[1].b==93 && t.points[3].time==Beat+30000);
    assert(t.points[0].a==60 && t.points[0].b==101 && t.points[2].a==10);
    tool(Undo); tool(Undo);
    assert(t.points[1].b==88 && t.points[3].time==Beat);
    tool(SwitchCC); tap(Click); turn(3,-1); step(0);
    assert(t.points[0].b==100 && t.points[1].b==88);

    // A recording started from an overlay can reorder the take. Returning
    // must rebuild FIFO pairs before LIFT and forget the stale selection.
    for (unsigned overlay:{unsigned(Mixer),unsigned(Tempo),20u}) {
        start();
        t.insert(Point{0,0x90,60,90,0}); t.insert(Point{Beat,0x80,60,67,0}); t.duration=Beat;
        tap(47); tap(16); tap(Click); tap(overlay); tap(Rec); key(39); step(0);
        assert(studio.recording && r.selected==1);
        step(45); key(39,OP1F_UP); tap(Stop); tap(overlay); step(0);
        assert(studio.page==Editor && !r.selected && t.count==4);
        validPairs(t,r);
        tap(Lift); step(0);
        assert(t.count==2 && t.points[0].a==53 && t.points[1].a==53);
        validPairs(t,r);
        assert(workspace()->encode(studio.song,studio.song.name,0,1));
        tool(Undo); assert(t.count==4); validPairs(t,r);
    }
    std::puts("PASS REC EDIT: same-time CC and note, mixed selection, record behind overlays, cut and undo");
}
