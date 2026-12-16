static void navigationTests() {
    start(); test::files.clear();
    assert(!studio.dirty() && test::textIs("T1 CH01"));
    for (unsigned k:{45u,46u,47u,16u,17u,18u,19u,20u,unsigned(Tempo),unsigned(Mixer)}) {
        tap(k); tap(T4); tap(Help); step(0);
        assert(studio.help && test::textIs("HELP") && test::textIs("BLUE") && test::textIs("RED"));
        assert(test::textIs("T4 CH04") && test::textIs("USB") && test::textIs("INTERNAL"));
        assert(!studio.dirty() && !studio.song.engines && test::sent.empty());
        tap(Drum); step(0);
        assert(!studio.help && !studio.running && !studio.recording);
    }
    assert(studio.page==TrackList && test::textIs("TRACKS"));
    turn(0,12); turn(1,1); tap(Click); tap(Click+1); step(0);
    Track& t=studio.track();
    assert(t.channel==15 && t.bus && t.mute && t.solo && studio.dirty() && test::textIs("*"));
    tap(Click); tap(Click+1); turn(2,-2); turn(3,3); tap(Click+2); step(0);
    assert(t.source==PatternOnly && t.chord.enabled && t.arp.enabled && !studio.armed(3));
    tap(Click+3); step(0); assert(studio.armed(3) && !studio.song.manualArm);
    tap(Drum); step(0); assert(studio.page==Projects && !studio.song.engines);
    fileOpRun(SaveSong); assert(test::textIs("SAVE VERIFIED"));
    assert(!studio.dirty() && !test::textIs("*"));
    tap(Seq); step(0); assert(studio.dirty());
    tap(Seq); step(0); assert(!studio.dirty());
    tap(46); turn(0,2); step(0); assert(!studio.dirty());
    tap(39); step(0); assert(studio.dirty());
    fileOpRun(LoadSong); assert(!studio.dirty());
    tap(16); tap(39); step(0); assert(studio.dirty());
    fileOpRun(SaveSong); assert(!studio.dirty());
    tap(45); turn(0,1); step(0); assert(studio.dirty());
    std::puts("PASS navigation: status, help, track overview, automatic arm and change indicators");
}
