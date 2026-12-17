// Exercise the layout through the card callbacks, including on-device
// modifiers, long values, help and destructive-action overlays.
static void expectControls() {
    step(0);
    assert(test::textIs("T4") && !test::textIs("SEQ ON") && !test::textIs("TAKES OFF"));
    if (studio.page!=TrackList) assert(!test::textIs("T1") && !test::textIs("T2") && !test::textIs("T3"));
    if (studio.help) {
        for (const char* c:{"BLUE","OCHRE","GRAY","RED"}) assert(test::textIs(c));
        return;
    }
    unsigned captions=0, values=0;
    for (const auto& r:test::visibleText) if (r.y>=173) {
        const int i=(r.x-8)/117;
        assert(i>=0 && i<4 && r.x>=8+i*117 && r.x+r.w<=121+i*117);
        if (r.y==181) captions|=1u<<i;
        else values|=1u<<i;
    }
    unsigned expected=studio.page==Routing && studio.router.tab==4 && studio.mode==Recorder ? 9 : 15;
    if (studio.page==Routing && studio.router.tab==studio.midiSetup()) expected=studio.mode==Concert?3:1;
    if (studio.page==Projects) {
        FileDesk& f=studio.files;
        expected=f.confirm?8:2;
        if (!f.confirm) {
            if (f.fileSource() && f.count) expected|=1;
            if (f.naming() && (!f.fileSource() || f.count)) expected|=4;
            if (!f.fileSource() || f.count) expected|=8;
        }
    }
    assert(captions==expected && values==expected);
}
static void checkView() {
    expectControls();
    key(Shift); expectControls(); key(Shift,OP1F_UP);
    tap(Help); expectControls(); tap(Help); expectControls();
    assert(!studio.help);
}
static void interfaceTests() {
    start();
    assert(test::textIs("CC 74") && !test::textIs("BOTH"));
    tap(46); tap(39); step(0);
    for (unsigned k:{45u,17u,18u,19u,20u,unsigned(Tempo),unsigned(Mixer)}) {
        tap(k); shifted(Lift); step(0);
        assert(studio.step().count==1);
    }
    tap(46); shifted(Lift); step(0); assert(studio.step().count==1);
    tap(Lift); step(0); assert(!studio.step().count);
    tap(Drop); step(0); assert(studio.step().count==1);
    tap(Help); tap(Play); step(0);
    assert(studio.running && !studio.help && studio.out.refs[0][53]);
    tap(Help); tap(Stop); step(0);
    assert(!studio.running && studio.help && test::textIs("STOPPED"));
    shifted(Stop); step(0); assert(test::textIs("PANIC"));
    tap(Rec); step(0); assert(studio.recording && !studio.help);
    tap(Stop); step(0);
    start();
    test::checkLayout=true;
    test::files.clear();
    test::files["01234567890123456789012345678901234.mid"]={};
    tap(T4); step(0);
    Track& t=studio.track();
    t.channel=15; t.transpose=-48; t.octave=-4; t.velocity=127;
    studio.song.bpm=300;
    studio.pattern().length=64;
    for (int j=0;j<Voices;++j) studio.step().put(j,127,65535);
    key(Mic); checkView(); key(Mic,OP1F_UP); step(0);
    t.arp.enabled=t.chord.enabled=1;
    t.route.local=0;
    test::sent.clear();
    for (unsigned k:{45u,46u,47u,17u,18u,19u}) {
        tap(k); checkView();
        tap(16); checkView();
        if (k==45) { tap(Right); checkView(); }
        if (k==47) { shifted(16); checkView(); shifted(16); }
        if (k==18) { tap(Click+3); checkView(); }
        tap(16); shifted(16); checkView();
        for (int j=1;j<(k==46?8:k==47?6:k==19?5:4);++j) { tap(Right); checkView(); }
        shifted(16); checkView();
    }
    tap(Tempo); checkView(); tap(Mixer); checkView();
    assert(test::textIs("P1") && test::textIs("PATTERN") && !test::textIs("CH") &&
           !test::textIs("PORT") && !test::textIs("USB"));
    tap(47); shifted(20); checkView();
    chooseAction(LoadSong); checkView(); assert(studio.files.count==1);
    chooseAction(NameSong); checkView(); turn(2,34); expectControls();
    chooseAction(SaveAs); checkView();
    tap(20); turn(1,NewSong); tap(Click+3); expectControls();
    assert(studio.files.confirm && test::textIs("STOP TO CANCEL"));
    tap(Stop); tap(47); step(0);
    studio.track().recMode=Replace;
    t.take.insert(Point{0,0x90,60,127,0}); t.take.insert(Point{Beat,0x80,60,64,0}); t.take.duration=Beat;
    tap(Rec); expectControls(); assert(studio.replacing()); tap(Stop); step(0);
    assert(!studio.running && !studio.recording && test::sent.empty());
    // NEW must land directly on LIVE, even after using a non-default gate.
    tap(20); turn(1,NewSong); tap(Click+3); step(0);
    assert(studio.files.confirm);
    tap(Click+3); step(0);
    assert(studio.page==Live && test::textIs("CC 74") && !studio.song.engines && !studio.dirty());
    test::rx=false; openRouting(); turn(0,15); step(0);
    assert(test::textIs("IN CH / OFFLINE") && test::textIs("16"));
    test::rx=true;
    // A group shortcut in CC view must never select and cut hidden notes.
    tap(47); tap(16); tap(39); tool(SwitchCC); tool(SelectChord); step(0);
    assert(studio.roll.automation && !studio.roll.selected && test::textIs("CHORD / SWITCH TO NOTES"));
    tap(Cut); step(0); assert(studio.track().take.count==2);
    // A distant high last event must not hide a low note at the playhead.
    start(); tap(47); step(0);
    Take& a=studio.track().take;
    a.duration=6*Bar;
    a.insert(Point{0,0x90,36,81,0}); a.insert(Point{Beat,0x80,36,64,0});
    a.insert(Point{5*Bar,0x90,108,97,0}); a.insert(Point{5*Bar+Beat,0x80,108,64,0});
    step(0); assert(test::textIs("C2") && !test::textIs("C8"));
    turn(0,80); step(0); assert(test::textIs("C8") && !test::textIs("C2"));
    test::checkLayout=false;
    test::visibleText.clear();
    test::files.clear();
    std::puts("PASS layout: header, 4 captions and values, help, setup, dialogs and long labels");
}
