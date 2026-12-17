// SPDX-License-Identifier: MIT
// A take's recording policy belongs to the track, not to the visible page.
static void recordedPair(Take& t,int pitch,u32 at=0,u32 length=Beat) {
    t.insert(Point{at,0x90,u8(pitch),99,0});
    t.insert(Point{at+length,0x80,u8(pitch),82,0});
    t.duration=at+length;
}
static void mixedArmSession() {
    start();
    performanceMode(TakeOnly);
    studio.song.manualArm=1;
    auto& tracks=studio.song.tracks;
    for (int i=0;i<Tracks;++i) {
        tracks[i].arm=1;
        recordedPair(tracks[i].take,60+i);
    }
    tracks[0].recMode=Replace;
    tracks[1].recMode=Overdub;
    tracks[2].recMode=tracks[3].recMode=Loop;
    tracks[2].bars=1; tracks[3].bars=2;
    tap(Rec); step(0);
    assert(studio.replaceMask==1 && test::textIs("REPLACE TAKE T1"));
    tap(Stop); tap(T2); tap(Rec); step(0);
    assert(studio.replaceMask==1 && !studio.recording);
    for (const Track& t:tracks) assert(t.take.count==2);
    tap(Rec); step(0);
    assert(studio.recording && studio.recordMask==15);
    assert(!tracks[0].take.count && tracks[1].take.count==2);
    assert(!tracks[1].take.loop && tracks[1].take.duration==Beat);
    assert(tracks[2].take.loop && tracks[2].take.duration==Bar);
    assert(tracks[3].take.loop && tracks[3].take.duration==2*Bar);
    for(int i=0;i<Tracks;++i) inject(0x90+i,45+i,80);
    step(32);
    for(int i=0;i<Tracks;++i) inject(0x80+i,45+i,71);
    for(int i=0;i<4;++i) step(500);
    assert(studio.players[2].base==Bar && !studio.players[3].base);
    tap(Stop); step(0);
    for(int i=0;i<Tracks;++i) assert(tracks[i].take.count==(i?4:2));
    // Reject the whole request before clearing the first take.
    tracks[3].bars=1;
    recordedPair(tracks[3].take,90,Bar);
    studio.saved.remember(studio.song);
    tap(T1); tap(Rec); tap(Rec); step(0);
    assert(!studio.recording && !studio.running && !studio.dirty() && !studio.replacing());
    assert(tracks[0].take.count==2 && tracks[3].take.count==6);
    assert(test::textIs("LOOP TOO SHORT"));
    // An unarmed track must never select or change another recording policy.
    tracks[3].arm=0; tracks[3].recMode=Replace;
    tap(T4); tap(Rec); step(0);
    assert(studio.replaceMask==1);
    shifted(Rec); step(0);
    assert(studio.recording && studio.recordMask==7 && tracks[0].take.count==2);
    assert(tracks[3].recMode==Replace && tracks[3].take.count==6);
    tap(Stop); step(0);
}
static void recordFocus() {
    start(); tap(47);
    recordedPair(studio.song.tracks[0].take,66);
    recordedPair(studio.song.tracks[1].take,71,Beat/2);
    tap(Rec); step(0);
    assert(studio.out.refs[0][66]);
    tap(T2); step(300);
    assert(studio.active==1 && studio.recordMask==1 && studio.recording);
    assert(!sent(packet(0x91,71,99)));
    step(200);
    assert(!studio.out.refs[0][66] && sent(packet(0x80,66,82)));
    inject(0x90,40,120); step(16); inject(0x80,40,30);
    tap(Rec); step(0);
    assert(!studio.recording && studio.song.tracks[0].take.count==4 && studio.track().take.count==2);
    tap(Stop); tap(46); tap(Rec); tap(T3); tap(39); step(0);
    assert(studio.recording && studio.recordMask==4 && studio.edit.cursor==1);
    assert(studio.pattern().steps[0].count==1 && !studio.song.tracks[1].patterns.current().steps[0].count);
    tap(Stop); step(0);
    std::puts("PASS recording isolation: mixed policies, protected takes, independent loops and track selection");
}
