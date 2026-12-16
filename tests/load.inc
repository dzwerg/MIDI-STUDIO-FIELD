// Four independent playback engines, monitored inputs and live layer owners.
static void trackIsolation() {
    start(); key(Seq); key(Tape); step(0);
    for (unsigned i=0;i<Tracks;++i) {
        Track& t=studio.song.tracks[i];
        t.route.layer=t.route.thru=1;
        t.patterns.current().steps[0].put(32,95,960);
        t.take.insert(Point{0,0x90,72,88,0});
        t.take.insert(Point{Beat,0x80,72,73,0});
        t.take.duration=Beat;
    }
    studio.updateProtection();
    key(Play); key(39); key(Mic);
    for (int c=0;c<Tracks;++c) inject(0x90+c,86,100);
    step(0);
    for (int i=0;i<Tracks;++i) {
        assert(studio.out.refs[i][32] && studio.out.refs[i][53]);
        assert(studio.out.refs[i][72] && studio.out.refs[i][86]);
        assert(studio.out.pedalOwners[i]==1);
    }
    test::sent.clear();
    key(T2,OP1F_DOWN_SHIFT,127,true); step(0);
    assert(studio.running && studio.song.tracks[1].mute);
    assert(test::sent.size()==5 && sent(packet(0xb1,64,0)));
    for (unsigned word:test::sent) assert(((word>>8)&15)==1);
    assert(studio.out.refs[0][53] && studio.out.refs[3][53]);
    key(Press); key(T4); key(Press,OP1F_UP); key(Click); key(Click,OP1F_UP); step(0);
    assert(studio.song.tracks[3].solo && studio.audibleMask()==8);
    for (int pitch:{32,53,72,86}) for (int i=0;i<Tracks;++i)
        assert(studio.out.refs[i][pitch]==(i==3));
    key(T4); step(0);
    studio.routeAction(Click+3); step(0);
    assert(!studio.out.refs[3][53] && !studio.out.pedalOwners[3]);
    key(Mic,OP1F_UP); key(39,OP1F_UP); key(Stop); step(0);
    // Sources that share a channel must retain the pedal while any owner holds it.
    start(); key(Seq); key(Tape); step(0);
    Track& t=studio.track();
    Step& s=studio.step();
    s.ccOn=1; s.cc=64; s.value=127;
    t.take.insert(Point{0,0xb0,64,127,0}); t.take.duration=Bar;
    studio.song.tracks[1].channel=0;
    studio.song.tracks[1].route.layer=1;
    key(Mic); key(Play); step(0);
    assert(studio.out.pedalOwners[0]==4);
    setSource(0,NoSource);
    assert(studio.out.pedalOwners[0]==2 && !sent(packet(0xb0,64,0)));
    key(T2,OP1F_DOWN_SHIFT,127,true); step(0);
    assert(studio.out.pedalOwners[0]==1 && !sent(packet(0xb0,64,0)));
    key(Mic,OP1F_UP); step(0);
    assert(!studio.out.pedalOwners[0] && nSent(packet(0xb0,64,0))==1);
    key(Stop); step(0);
}
static void fourTrackLoad() {
    start(); key(Seq); key(Tape); step(0);
    const unsigned bars=64;
    studio.song.bpm=300;
    studio.clockOption(1,true);
    studio.song.manualArm=1;
    studio.song.recMode=Loop; studio.song.bars=1;
    for (int i=0;i<Tracks;++i) {
        Track& t=studio.song.tracks[i];
        t.arm=1;
        Pattern& p=t.patterns.current();
        p.length=Steps; p.rate=Rates-1;
        for (Step& st:p.steps) for (int j=0;j<Voices;++j) st.put(40+j,100);
        t.take.insert(Point{0,0x90,96,98,0});
        t.take.insert(Point{Beat,0x80,96,71,0});
    }
    key(Rec); step(0);
    // Exact 800 ms bars, 50 frames/bar. The driver accepts all submissions.
    for (unsigned bar=0;bar<bars;++bar) for (int f=0;f<50;++f) {
        for (int i=0;i<Tracks;++i) {
            if (f==10) inject(0x90+i,bar+60,85);
            if (f==20) inject(0x80+i,bar+60,74);
        }
        if (f==32) studio.song.tracks[bar%Tracks].patterns.current().steps[0].tones[1].velocity=75;
        step(16);
        assert(studio.recording && studio.running && !device.lost && !studio.out.queued());
    }
    key(Stop); step(0);
    assert(!studio.out.dropped && nSent(packet(0xf8))==bars*96);
    assert(nSent(packet(0xfa))==1 && nSent(packet(0xfc))==1);
    unsigned gates[Tracks][128]={}, attacks[Tracks]={};
    for (unsigned word:test::sent) {
        u8 status=word>>8, ch=status&15, p=word>>16;
        if ((status&0xf0)==0x90) {
            assert(ch<Tracks && p<128 && !gates[ch][p]);
            ++gates[ch][p];
            if (p>=40 && p<40+Voices) ++attacks[ch];
        } else if ((status&0xf0)==0x80) {
            assert(ch<Tracks && p<128 && gates[ch][p]==1);
            --gates[ch][p];
        }
    }
    for (int i=0;i<Tracks;++i) {
        assert(studio.song.tracks[i].take.count==2+bars*2);
        assert(attacks[i]==(bars*Steps+1)*Voices);
        for (int p=0;p<128;++p) assert(!gates[i][p] && !studio.out.refs[i][p]);
    }
    std::puts("PASS load: isolated mute, solo, enable and sustain, 4x16 voices at 300 BPM, "
              "64 bars with synchronized playback, overdub and edits");
}
