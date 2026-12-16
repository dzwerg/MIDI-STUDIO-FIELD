static std::vector<int> attacks(unsigned channel=0) {
    std::vector<int> result;
    for (unsigned word:test::sent) if (u8(word>>8)==(0x90|channel) && (word>>24))
        result.push_back(u8(word>>16));
    return result;
}
static void playTriad() { key(28); key(39); key(41); step(0); }
static void liftTriad() { key(28,OP1F_UP); key(39,OP1F_UP); key(41,OP1F_UP); step(0); }
static void harmonyTests() {
    start();
    tap(18); tap(16); tap(Click+3); tap(39); tap(41); tap(28); tap(Click+3); step(0);
    assert(studio.page==Editor && test::textIs("CHORD EDIT") && studio.harmonizes(0) && !studio.track().chord.enabled);
    assert(studio.track().chord.current().count==3 && !studio.chords.learning && test::sent.empty());
    tap(Rec); key(39,OP1F_DOWN,92); step(0);
    assert((attacks()==std::vector<int>{53,57,60}));
    assert(studio.track().take.count==3);
    turn(0,1); turn(3,5); step(80); key(39,OP1F_UP); tap(Stop); step(0);
    Take& t=studio.track().take;
    assert(t.count==6 && sent(packet(0x80,57,64)) && sent(packet(0x80,60,64)));
    for (int i=0;i<3;++i) {
        assert(t.points[i].b==92 && t.points[i+3].a==t.points[i].a && t.points[i+3].time==19200);
    }
    tap(46); tap(39); tap(14); tap(28); step(0);
    assert(studio.step().count==3 && studio.step().tones[1].pitch==56);
    tap(39); tap(14); tap(28); step(0); assert(!studio.step().count);
    studio.restore(false); studio.restore(false); studio.restore(false); step(0); assert(studio.step().count==3);
    tap(18); tap(16); shifted(Lift); turn(0,6); tap(Drop); tap(Click+2); turn(2,-3); step(0);
    Shape& s=studio.track().chord.current();
    assert(s.count==4 && s.offset[3]==-2);
    tap(Click+1); step(0); assert(s.count==3);
    tap(Click); step(0); assert(s.count==3);
    tap(Click); step(0); assert(s.count==1);
    tap(Click+3); tap(28); tap(39); tap(41); tap(Click+3); step(0);
    assert(s.count==3 && s.offset[1]==-7 && s.offset[2]==-3);
    tap(17); turn(0,2); turn(1,1); turn(2,2); turn(3,3); tap(16); turn(0,12); tap(16); tap(Click+3); step(0);
    test::files.clear(); fileOpRun(SaveSong); start(); fileOpRun(LoadSong);
    const ArpConfig& a=studio.track().arp;
    assert(!a.enabled && a.hold && a.order==Mirror && a.rate==5 && a.octaves==3 && a.gate==68 && a.swing==12);
    assert(studio.track().chord.current().offset[1]==-7 && studio.track().chord.selected==7);
    const int orders[][5]={{53,57,60,53,57},{60,57,53,60,57},{53,57,60,57,53},
                           {0,0,0,0,0},{60,53,57,60,53}};
    for (int mode=0;mode<=Played;++mode) {
        start(); tap(17); if (mode) turn(0,mode); playTriad();
        assert(!studio.running && test::textIs("ARPEGGIATOR"));
        for (int j=0;j<4;++j) step(125);
        auto notes=attacks();
        assert(notes.size()==5);
        for (int j=0;j<5;++j) {
            if (mode==Shuffle) assert(notes[j]==53 || notes[j]==57 || notes[j]==60);
            else assert(notes[j]==orders[mode][j]);
        }
        liftTriad(); step(125);
        assert(attacks().size()==5 && !studio.performance[0].sounding && !studio.performance[0].length);
    }
    start(); tap(17); tap(Click+3); turn(2,1); turn(3,-15); tap(16); turn(0,20); tap(16);
    key(39); step(0); key(39,OP1F_UP); step(74); assert(!sent(packet(0x80,53,64)));
    step(2); assert(sent(packet(0x80,53,64)));
    step(73); assert(attacks().size()==1); step(1); assert(attacks().back()==65);
    step(100); assert((attacks()==std::vector<int>{53,65,53}));
    key(41); step(0); assert(attacks().back()==57);
    key(41,OP1F_UP); tap(Click+3); step(0); assert(!studio.performance[0].sounding);
    start();
    tap(17); turn(3,-15); tap(19); turn(3,3); turn(2,2); tap(Rec); key(39); step(0);
    for (int i=0;i<4;++i) step(100);
    key(39,OP1F_UP); tap(Stop); step(0);
    assert(t.count==8 && (attacks()==std::vector<int>{53,57,60,53}));
    assert(t.points[0].time==0 && t.points[1].time==15000 && t.points[2].time==30000 && t.points[4].a==60);
    assert(t.points[7].time==96000);
    test::sent.clear(); tap(Play); step(0); step(400);
    assert((attacks()==std::vector<int>{53,57,60,53})); // no second harmonization
    start(); openRouting(); tap(Click+2); turn(1,2); tap(18); tap(Click); tap(Rec);
    inject(0x90,60,100); step(0); assert((attacks(2)==std::vector<int>{60,64,67}));
    step(50); inject(0x80,60,35); tap(Stop); step(0);
    assert(t.count==6 && t.points[3].b==35 && t.points[5].a==67 && t.points[5].release());
    start();
    for (int i=0;i<Tracks;++i) {
        auto& tr=studio.song.tracks[i];
        tr.route.layer=1; tr.arp.enabled=1; tr.arp.rate=i*2;
    }
    tap(19); key(39); step(0); step(500);
    assert(attacks(0).size()==2 && attacks(1).size()==3 && attacks(2).size()==5 && attacks(3).size()==9);
    tap(Stop); step(0);
    for (int i=0;i<Tracks;++i) assert(!studio.performance[i].size && !studio.out.refs[i][53]);
    std::puts("PASS harmony: 5 arp orders, hold, octave, swing, 4 rates, chords, step and generated takes");
}
