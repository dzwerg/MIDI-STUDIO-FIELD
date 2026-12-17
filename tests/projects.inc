static void chooseAction(int op) {
    FileDesk& f=studio.files;
    assert(studio.page==Projects && f.offers(op));
    int delta=0;
    for (int j=0;j<FileOps;++j) if (f.offers(j))
        delta+=(j<op)-(j<f.op);
    if (delta) turn(1,delta);
    step(0);
    assert(f.op==op);
}
static void chooseFile(const char* name) {
    FileDesk& f=studio.files;
    assert(f.fileSource());
    if (f.index) turn(0,-f.index);
    step(0);
    for (int i=0;i<f.count;++i) {
        if (sameName(f.selected(),name)) return;
        turn(0,1); step(0);
    }
    std::fprintf(stderr,"missing file %s in %d entries\\n",name,f.count);
    assert(false);
}
static void redAction() {
    tap(Click+3); step(0);
    if (studio.files.confirm) { tap(Click+3); step(0); }
}
static void fileOpRun(int op,const char* name=nullptr) {
    if (studio.page!=Projects || studio.contextFiles) { tap(20); step(0); }
    chooseAction(op);
    if (name) chooseFile(name);
    redAction();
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
static void legacySlots() {
    // Exercise the original two-generation codec without writing an old
    // slot from the 1.0 browser. Both generations are selectable by name.
    start(); test::files.clear();
    populate(studio.song);
    DiskWorkspace& w=*workspace();
    ProjectSlot info;
    ++test::drawing;
    info.scan(w,0);
    assert(info.empty() && info.save(w,studio.song,studio.song.name));
    auto original=test::files["msf01a.msf"];
    studio.song.bpm=117;
    assert(info.save(w,studio.song,studio.song.name) && info.newest().serial==2);
    assert(info.fetch(w,true)); verifySong(w.staged);
    for (int mode=1;mode<=3;++mode) {
        test::writeMode=mode; studio.song.bpm=80;
        assert(!info.save(w,studio.song,studio.song.name));
        test::writeMode=0;
        info.scan(w,0);
        assert(info.fetch(w) && w.staged.bpm==117);
    }
    test::files["msf01a.msf"]=original;
    info.scan(w,0);
    assert(info.used() && info.older() && info.winner==1);
    test::removeMode=1; assert(!info.erase()); test::removeMode=0;
    assert(test::files.count("msf01a.msf") && test::files.count("msf01b.msf"));
    test::files["msf01b.msf"].back()^=1;
    info.scan(w,0);
    assert(info.winner==0 && std::string(info.status())=="RECOVERED");
    --test::drawing;
    start(); fileOpRun(LoadSong,"msf01b.msf"); verifySong(studio.song);
    assert(test::textIs("RECOVERED COPY / SAVE AS PRJ") && studio.dirty());
    unsigned before=test::writes;
    fileOpRun(EraseSong,"msf01a.msf");
    assert(test::textIs("LEGACY / LOAD ONLY") && test::files["msf01a.msf"]==original);
    chooseAction(LoadSong); chooseFile("msf01b.msf");
    tap(Click+3); step(0); assert(studio.files.confirm);
    test::files["msf01b.msf"][20]^=1;
    tap(Click+3); step(0);
    assert(test::textIs("FILE CHANGED / RETRY") && test::writes==before);
    fileOpRun(SaveSong);
    assert(test::files.count("STUDIO TEST.prj") && test::files["msf01a.msf"]==original);
    ++test::drawing;
    studio.song.bpm=59; info.scan(w,0);
    assert(info.save(w,studio.song,studio.song.name) && info.winner==1);
    test::files["msf01b.msf"][4]=Format+1;
    info.scan(w,0);
    assert(info.locked() && std::string(info.status())=="NEW FORMAT");
    assert(!info.save(w,studio.song,studio.song.name) && !info.erase());
    test::files["msf03a.msf"]={1,2,3}; info.scan(w,2);
    assert(info.locked() && !info.save(w,studio.song,studio.song.name));
    info.scan(w,1); assert(info.save(w,studio.song,studio.song.name));
    assert(info.save(w,studio.song,studio.song.name) && info.erase());
    assert(!test::files.count("msf02a.msf") && !test::files.count("msf02b.msf"));
    --test::drawing;
    fileOpRun(LoadSong,"msf01b.msf"); assert(test::textIs("NEW FORMAT"));
    test::files.clear();
}
static void projectTests() {
    test::files.clear(); firstContinue();
    fileCodecTests(); legacySlots();
    test::files.clear(); test::reads=test::writes=test::removes=0;
    start(); populate(studio.song);
    tap(20); step(0); assert(studio.page==Projects && test::textIs("PROJECTS"));
    tap(Click+3); step(0); assert(!studio.files.confirm && test::writes==1);
    tap(Click+3); step(0); assert(studio.files.confirm && test::writes==1);
    step(2600); assert(studio.files.confirm && test::writes==1);
    tap(Stop); step(0); assert(!studio.files.confirm);
    const char* name="STUDIO TEST.prj";
    assert(test::writes==1 && sameName(studio.files.saved.project.data,name) && test::files.count(name));
    auto original=test::files[name];
    studio.song.bpm=117; fileOpRun(SaveSong);
    assert(test::files["STUDIO TEST~001.prj"]==original && getLE(test::files[name].data()+12)==2);
    fileOpRun(NewSong); assert(studio.song.bpm==120 && !studio.track().take.count && !studio.files.saved.project.n);
    fileOpRun(LoadSong,name); assert(studio.song.bpm==117 && studio.out.protect);
    fileOpRun(LoadSong,"STUDIO TEST~001.prj"); verifySong(studio.song);
    chooseAction(CopySong); turn(3,1); redAction();
    assert(test::files["TTUDIO TEST~001.prj"]==original && studio.song.name[0]=='S');
    chooseAction(NameSong); chooseFile("TTUDIO TEST~001.prj"); turn(3,1); redAction();
    assert(test::files["UTUDIO TEST~001.prj"]==original && !test::files.count("TTUDIO TEST~001.prj"));
    fileOpRun(LoadSong,"UTUDIO TEST~001.prj"); verifySong(studio.song); assert(studio.song.name[0]=='U');
    test::removeMode=1; fileOpRun(EraseSong,"UTUDIO TEST~001.prj"); test::removeMode=0;
    assert(test::files.count("UTUDIO TEST~001.prj") && test::textIs("DELETE FAILED"));
    fileOpRun(EraseSong,"UTUDIO TEST~001.prj");
    assert(!test::files.count("UTUDIO TEST~001.prj") && studio.dirty());
    verifySong(studio.song);
    fileOpRun(LoadSong,name);
    for (int mode=1;mode<=3;++mode) {
        test::writeMode=mode; studio.song.bpm=80; fileOpRun(SaveSong);
        assert(test::textIs("BACKUP FAILED / ORIGINAL SAFE"));
        test::writeMode=0;
        fileOpRun(LoadSong,name);
        assert(studio.song.bpm==117);
    }
    chooseAction(SaveSong);
    tap(Click+3); step(0); assert(studio.files.confirm);
    unsigned old=test::writes;
    test::memoryReady=false; tap(Click+3); step(0); test::memoryReady=true;
    assert(!studio.files.confirm && test::writes==old);
    test::files[name][4]=Format+1;
    fileOpRun(SaveSong); assert(test::textIs("NEW FORMAT") && test::writes==old);
    test::files[name]={1,2,3}; fileOpRun(SaveSong); assert(test::writes==old);
    test::files[name]=original;
    test::readMode=OP1F_FAILED; fileOpRun(SaveSong); test::readMode=0;
    assert(test::writes==old);
    test::memoryReady=false; fileOpRun(SaveSong); test::memoryReady=true;
    assert(test::writes==old);
    tap(47); tap(Play); step(0); fileOpRun(SaveSong); assert(test::textIs("STOP FIRST") && test::writes==old);
    tap(Stop); step(0);
    fileOpRun(SaveSong); assert(test::writes==old+2);
    tap(Click+3); step(0); test::files[name][20]^=1;
    tap(Click+3); step(0); assert(test::textIs("FILE CHANGED / RETRY") && test::writes==old+2);
    std::puts("PASS projects: A/B recovery, cold start, sources, rename, copy, delete, CRC and bounds");
}
