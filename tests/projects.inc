static void fileOpRun(int op,int slot=0) {
    if (studio.page!=Projects) { tap(20); step(0); }
    int diff=slot-studio.files.slot;
    if (diff) turn(0,diff);
    if (studio.files.op!=op) turn(1,op-studio.files.op);
    step(125);
    tap(Click+3); step(0);
    if (studio.files.confirm) { tap(Click+3); step(0); }
}
static void populate(Project& p) {
    p.init();
    copyName(p.name,"STUDIO TEST ");
    p.bpm=147; p.tracks[0].recMode=Loop; p.tracks[0].bars=32; p.tracks[0].quant=2; p.clockOut=p.transportOut=1;
    for (int i=0;i<Tracks;++i) {
        Track& t=p.tracks[i];
        t.source=i;
        t.channel=15-i;
        t.input=i==0?int(Omni):i==1?int(Disabled):i;
        t.transpose=-12+i; t.octave=i-2; t.velocity=88+i;
        t.route.layer=i&1; t.route.source[2]=94+i;
        t.route.thru=i&1; t.route.low=i; t.route.high=18+i;
        t.cc[2]=91+i; t.value[2]=120-i;
        t.patterns.selected=i;
        for (int j=0;j<Banks;++j) {
            Pattern& pattern=t.patterns.banks[j];
            pattern.length=64-j; pattern.rate=j; pattern.swing=50-j;
            Step& e=pattern.steps[63-j];
            e.put(52+i,127-i,65535);
            e.chance=60; e.micro=-24; e.tie=1; e.repeat=4;
            e.cc=96; e.value=120; e.ccOn=1;
        }
        t.take.duration=Bar;
        t.take.loop=i&1;
        t.take.insert(Point{145,0x90,u8(48+i),100,0});
        t.take.insert(Point{180,0xb0,1,87,0});
        t.take.insert(Point{185,0xe0,5,74,0});
        t.take.insert(Point{Bar,0x80,u8(48+i),96,0});
    }
}
static void verifySong(const Project& p) {
    assert(p.bpm==147 && p.tracks[0].recMode==Loop && p.transportAuto && p.clockOut && p.transportOut);
    for (int i=0;i<Tracks;++i) {
        const Track& t=p.tracks[i];
        assert(t.source==i && t.channel==15-i && t.transpose==-12+i && t.octave==i-2);
        assert(t.route.low==i && t.route.high==18+i && t.route.source[2]==94+i);
        assert(t.route.thru==(i&1) && t.route.layer==(i&1) && t.cc[2]==91+i && t.value[2]==120-i);
        assert(t.patterns.selected==i);
        for (int j=0;j<Banks;++j) {
            const Step& e=t.patterns.banks[j].steps[63-j];
            assert(e.count==1 && e.tones[0].pitch==52+i && e.tones[0].length==65535 && e.ccOn);
            assert(e.micro==-24 && e.tie && e.repeat==4 && e.cc==96 && e.value==120);
        }
        assert(t.take.count==4 && t.take.points[2].b==74 && t.take.points[3].time==Bar);
    }
}
static void fileCodecTests() {
    start();
    DiskWorkspace& w=*workspace();
    Project& p=studio.song;
    populate(p);
    u32 n=w.encode(p,p.name,4,91);
    assert(n>=2500 && n<MaxFile && w.decode(n,4)==Valid);
    verifySong(w.staged);
    std::vector<u8> copy(w.data,w.data+n);
    auto restore=[&](){ std::copy(copy.begin(),copy.end(),w.data); };
    assert(w.decode(n,5)==UnknownFile);
    for (unsigned j=0;j<n;++j) assert(w.decode(j,4)!=Valid);
    for (unsigned j=0;j<n;j+=37) {
        w.data[j]^=1; assert(w.decode(n,4)!=Valid); w.data[j]^=1;
    }
    w.data[4]=Format+1; assert(w.decode(n,4)==Future); restore();
    auto invalid=[&](unsigned at,u8 value) {
        w.data[at]=value;
        putLE(w.data+20,checksum(w.data,n));
        assert(w.decode(n,4)==Damaged);
        restore();
    };
    invalid(HeaderSize+12,0); // Tempo is zero
    invalid(HeaderSize+23,16); // First output channel
    invalid(HeaderSize+25,4); // Invalid playback bit mask
    invalid(HeaderSize+23+16,24); // Key range exceeds keyboard
    assert(w.decode(n,4)==Valid);
    // Full data set: every bank populated, 16 tones per step, 4096 events per track.
    for (Track& t:p.tracks) {
        for (Pattern& pat:t.patterns.banks) for (Step& st:pat.steps) {
            st.init();
            for (int k=0;k<Voices;++k) st.put(k+36,80,40);
        }
        t.take.reset(); t.take.duration=Bar;
        for (int j=0;j<Events;++j) t.take.insert(Point{u32(j),0xb0,1,u8(j&127),0});
    }
    n=w.encode(p,p.name,15,0xffffffff);
    assert(n>250000 && n<MaxFile && w.decode(n,15)==Valid);
    assert(w.staged.tracks[3].take.count==Events && w.staged.tracks[3].patterns.banks[7].steps[63].count==16);
    auto& t=p.tracks[0].take;
    t.points[0]=Point{0,0x80,90,32,0}; assert(!w.encode(p,p.name,0,9));
    t.points[0]=Point{0,0x90,90,32,0}; assert(!w.encode(p,p.name,0,9));
    t.points[0]=Point{0,0xb0,1,0,0}; t.points[1].time=3000;
    assert(!w.encode(p,p.name,0,9));
}
static void firstContinue() {
    start(); tap(46); step(0);
    studio.step().put(60,77);
    studio.step().micro=20; // 48 ticks at the default sixteenth note
    studio.clockOption(1,true);
    for (int pass=0;pass<2;++pass) {
        if (pass) {
            fileOpRun(SaveSong);
            fileOpRun(LoadSong);
            assert(test::textIs("PROJECT LOADED"));
        }
        test::sent.clear();
        key(Play,OP1F_DOWN_SHIFT,127,true); step(0);
        assert(test::sent.size()==1 && sent(packet(0xfb)));
        studio.clockOption(0,false);
        step(20);
        assert(studio.running && !sent(packet(0xf8)) && !sent(packet(0x90,60,77)));
        step(5);
        assert(nSent(packet(0xf8))==1 && nSent(packet(0x90,60,77))==1);
        key(Stop); step(0);
    }
}
static void projectTests() {
    test::files.clear(); firstContinue();
    fileCodecTests();
    test::files.clear(); test::reads=test::writes=test::removes=0;
    start(); populate(studio.song);
    tap(20); step(0); assert(studio.page==Projects && test::textIs("PROJECTS"));
    tap(Click+3); step(0); assert(!studio.files.confirm && test::writes==1);
    tap(Click+3); step(0); assert(studio.files.confirm && test::writes==1);
    step(2600); assert(studio.files.confirm && test::writes==1);
    tap(Stop); step(0); assert(!studio.files.confirm);
    assert(test::writes==1 && studio.files.active==0 && test::files.count("msf01a.msf"));
    auto original=test::files["msf01a.msf"];
    studio.song.bpm=117; fileOpRun(SaveSong);
    assert(test::files.count("msf01b.msf") && studio.files.info.newest().serial==2);
    fileOpRun(NewSong); assert(studio.song.bpm==120 && !studio.track().take.count && studio.files.active==Slots);
    fileOpRun(LoadSong); assert(studio.song.bpm==117 && studio.out.protect);
    fileOpRun(PreviousSong); verifySong(studio.song);
    fileOpRun(CopySong,1); assert(studio.files.active==0 && test::files.count("msf02a.msf"));
    turn(3,1); step(0);
    fileOpRun(NameSong,1);
    assert(studio.files.info.newest().title[0]=='T' && studio.song.name[0]=='S');
    fileOpRun(LoadSong,1); verifySong(studio.song); assert(studio.song.name[0]=='T');
    test::removeMode=1; fileOpRun(EraseSong,1); test::removeMode=0;
    assert(test::files.count("msf02a.msf") && test::files.count("msf02b.msf"));
    fileOpRun(EraseSong,1);
    assert(!test::files.count("msf02a.msf") && !test::files.count("msf02b.msf"));
    verifySong(studio.song);
    for (int mode=1;mode<=3;++mode) {
        test::writeMode=mode; studio.song.bpm=80; fileOpRun(SaveSong);
        assert(test::textIs("SAVE FAILED / CHECK SLOT"));
        test::writeMode=0;
        fileOpRun(LoadSong);
        assert(studio.song.bpm==117);
    }
    test::files["msf01a.msf"]=original;
    test::files["msf01b.msf"].back()^=1;
    // Simulated cold boot retains only the on-disk files.
    start(); fileOpRun(LoadSong); verifySong(studio.song);
    assert(test::textIs("RECOVERED COPY") && studio.files.info.winner==0);
    unsigned before=test::writes;
    turn(1,SaveSong-studio.files.op); step(0);
    tap(Click+3); step(0); assert(studio.files.confirm);
    test::files["msf01b.msf"][20]^=1;
    tap(Click+3); step(0);
    assert(test::textIs("SLOT CHANGED / RETRY") && test::writes==before);
    tap(Click+3); step(0); assert(studio.files.confirm);
    test::memoryReady=false; tap(Click+3); step(0); test::memoryReady=true;
    assert(!studio.files.confirm && test::writes==before);
    studio.song.bpm=59; fileOpRun(SaveSong); assert(studio.files.info.winner==1);
    test::files["msf01b.msf"][4]=Format+1;
    start(); tap(20); step(0); assert(test::textIs("NEW FORMAT"));
    unsigned old=test::writes; fileOpRun(SaveSong); assert(test::writes==old);
    test::files["msf03a.msf"]={1,2,3}; fileOpRun(SaveSong,2); assert(test::writes==old);
    test::readMode=OP1F_FAILED; fileOpRun(SaveSong,4); test::readMode=0;
    assert(test::writes==old);
    test::memoryReady=false; fileOpRun(SaveSong,5); test::memoryReady=true;
    assert(test::writes==old);
    tap(47); tap(Play); step(0); fileOpRun(SaveSong,6); assert(test::textIs("STOP FIRST") && test::writes==old);
    tap(Stop); step(0);
    fileOpRun(SaveSong,6); assert(test::writes==old+1);
    tap(Click+3); step(0); test::files["msf07b.msf"]={1,2,3};
    tap(Click+3); step(0); assert(test::textIs("SLOT CHANGED / RETRY") && test::writes==old+1);
    std::puts("PASS projects: A/B recovery, cold start, sources, rename, copy, delete, CRC and bounds");
}
