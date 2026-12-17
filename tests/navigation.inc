static void navigationTests() {
    // Switching out of SEQ EDIT restores the recorder's own time scale.
    start(); tap(47); tap(16); shifted(16); turn(2,2); shifted(16); tap(16); step(0);
    assert(studio.takeGrid[0]==6);
    tap(46); tap(16); step(0); assert(studio.roll.grid==4);
    tap(16); tap(47); turn(0,1); step(0);
    assert(studio.roll.grid==6 && studio.takeTime[0]==unit(6)*PerTick);
    start(); test::files.clear();
    assert(!studio.dirty() && test::textIs("T1"));
    for (unsigned k:{45u,46u,47u,16u,17u,18u,19u,20u,unsigned(Tempo),unsigned(Mixer)}) {
        tap(k); tap(T4); tap(Help); step(0);
        assert(studio.help && test::textIs("HELP") && test::textIs("BLUE") && test::textIs("RED"));
        assert(test::textIs("T4") && !test::textIs("USB") && !test::textIs("INTERNAL"));
        assert(!studio.dirty() && !studio.song.engines && test::sent.empty());
        tap(Help); step(0);
        assert(!studio.help && !studio.running && !studio.recording);
    }
    assert(studio.page==TrackList && test::textIs("MIXER"));
    turn(0,1); turn(1,1); step(0);
    Track& t=studio.track();
    assert(t.channel==3 && !t.bus && t.mute && t.solo && studio.dirty() && test::textIs("*"));
    tap(Click); tap(Click+1); turn(2,1); turn(3,3); tap(Click+2); step(0);
    assert(t.source==PatternOnly && t.chord.enabled && t.arp.enabled && !studio.armed(3));
    tap(Click+3); step(0); assert(studio.armed(3) && !studio.song.manualArm);
    tap(Mixer); step(0); assert(studio.page==Concert && !studio.song.engines);
    fileOpRun(SaveSong); assert(test::textIs("SAVE VERIFIED"));
    assert(!studio.dirty() && !test::textIs("*"));
    tap(19); turn(2,1); step(0); assert(studio.dirty());
    turn(2,-1); step(0); assert(!studio.dirty());
    tap(46); turn(0,2); step(0); assert(!studio.dirty());
    tap(39); step(0); assert(studio.dirty());
    fileOpRun(LoadSong); assert(!studio.dirty());
    tap(47); tap(16); tap(39); step(0); assert(studio.dirty());
    fileOpRun(SaveSong); assert(!studio.dirty());
    tap(45); turn(0,1); step(0); assert(studio.dirty());
    start(); tap(46); turn(0,7); tap(T2); turn(0,4); tap(T1); step(0);
    for (unsigned k:{16u,20u,unsigned(Tempo),unsigned(Mixer)}) {
        tap(k); step(0);
        assert(studio.mode==Sequencer && studio.page!=Sequencer);
        tap(k); step(0);
        assert(studio.page==Sequencer && studio.edit.cursor==7 && !studio.dirty());
    }
    for (unsigned k:{16u,20u}) {
        shifted(k); step(0);
        assert(studio.page!=Sequencer && studio.mode==Sequencer);
        shifted(k); step(0);
        assert(studio.page==Sequencer && studio.edit.cursor==7 && !studio.dirty());
    }
    tap(T2); step(0); assert(studio.edit.cursor==4);
    tap(18); turn(1,1); turn(2,1); turn(3,76); tap(39); step(0);
    assert(sent(packet(0x91,77,76)) && sent(packet(0x91,69,76)) && sent(packet(0x91,72,76)));
    tap(47); turn(0,3); turn(1,1); turn(2,5); turn(3,1); tap(T1); step(0);
    assert(studio.roll.time==0 && studio.roll.zoom==2 && !studio.track().quant);
    tap(T2); tap(16); tap(16); step(0);
    assert(studio.roll.time==90000 && studio.roll.zoom==3 && studio.track().recMode==Loop && studio.track().quant==5);
    std::puts("PASS navigation: status, help, track overview, automatic arm and change indicators");
}
