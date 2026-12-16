// Exercise the layout through the card callbacks, including on-device
// modifiers, long values, help and destructive-action overlays.
static void expectControls() {
    step(0);
    assert(test::textIs("T4 CH16") && test::textIs((studio.sources(3)&PatternOnly)?"SEQ ON":"SEQ OFF") &&
           test::textIs((studio.sources(3)&TakeOnly)?"TAKES ON":"TAKES OFF"));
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
    assert(captions==15 && values==15);
}
static void checkView() {
    expectControls();
    key(Shift); expectControls(); key(Shift,OP1F_UP);
    tap(Help); expectControls(); tap(Help); expectControls();
    assert(!studio.help);
}
static void interfaceTests() {
    start();
    assert(test::textIs("CONTROLLER") && !test::textIs("BOTH"));
    tap(46); tap(39); step(0);
    for (unsigned k:{45u,17u,18u,19u,20u,unsigned(Tempo),unsigned(Mixer)}) {
        tap(k); shifted(Lift); step(0);
        assert(studio.step().count==1);
    }
    tap(46); shifted(Lift); step(0); assert(!studio.step().count);
    shifted(Drop); step(0); assert(studio.step().count==1);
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
    for (unsigned k:{45u,46u,47u,16u,17u,18u,19u,20u,unsigned(Tempo),unsigned(Mixer)}) {
        tap(k); checkView();
        if (k==Mixer || k==Tempo) continue;
        tap(Synth); checkView();
        if (k==46 || k==19) {
            tap(Drop); checkView();
            tap(Drop); checkView();
        }
        if (k==16) { tap(Click); checkView(); tap(Drum); checkView(); }
        if (k==20) { tap(Click+3); expectControls(); assert(studio.midiFiles.confirm); }
    }
    tap(20); turn(1,NewSong); tap(Click+3); expectControls();
    assert(studio.files.confirm && test::textIs("DRUM CANCEL"));
    tap(Drum); tap(47); step(0);
    studio.track().recMode=Replace;
    t.take.insert(Point{0,0x90,60,127,0}); t.take.insert(Point{Beat,0x80,60,64,0}); t.take.duration=Beat;
    tap(Rec); expectControls(); assert(studio.replacing()); tap(Drum); step(0);
    assert(!studio.running && !studio.recording && test::sent.empty());
    // NEW must land directly on LIVE, even after using a non-default gate.
    tap(20); turn(1,NewSong); tap(Click+3); step(0);
    assert(studio.files.confirm);
    tap(Click+3); step(0);
    assert(studio.page==Live && test::textIs("CONTROLLER") && !studio.song.engines && !studio.dirty());
    test::rx=false; openRouting(); turn(0,15); step(0);
    assert(test::textIs("IN CH / OFFLINE") && test::textIs("16"));
    test::rx=true;
    // A group shortcut in CC view must never select and cut hidden notes.
    tap(47); tap(16); tap(39); tap(Click+1); shifted(Click+3); step(0);
    assert(studio.roll.automation && !studio.roll.selected && test::textIs("CHORD / SWITCH TO NOTES"));
    tap(Cut); step(0); assert(studio.track().take.count==2);
    test::checkLayout=false;
    test::visibleText.clear();
    test::files.clear();
    std::puts("PASS layout: header, 4 captions and values, help, setup, dialogs and long labels");
}
