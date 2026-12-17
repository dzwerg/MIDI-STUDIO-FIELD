// SPDX-License-Identifier: MIT
static void contextAction(int op,const char* name=nullptr) {
    if (studio.page!=Projects || !studio.contextFiles) { shifted(20); step(0); }
    chooseAction(op);
    if (name) chooseFile(name);
    redAction();
}
static void browserExchange() {
    // Mido checks the bytes actually delivered by the browser to the file API.
    const char* dir=std::getenv("MSF_INTEROP");
    if (!dir) return;
    auto save=[&](const char* mock,const char* path) {
        const auto& data=test::files.at(mock);
        std::string target=std::string(dir)+"/"+path;
        FILE* file=std::fopen(target.c_str(),"wb");
        assert(file && data.size()>50 && std::fwrite(data.data(),1,data.size(),file)==data.size());
        assert(std::fclose(file)==0);
    };
    start(); test::files.clear();
    tap(47); tap(T3); step(0);
    for (int j=0;j<Tracks;++j) {
        Track& tr=studio.song.tracks[j];
        tr.channel=15-j; tr.transpose=2*j; tr.source=TakeOnly;
        Take& a=tr.take;
        a.duration=2*Beat;
        a.insert(Point{0,0xb0,1,u8(52+j),0});
        a.insert(Point{u32(j*30000),0x90,u8(62+j),u8(93-j),0});
        a.insert(Point{u32(j*30000+60000),0x80,u8(62+j),u8(64+j),0});
    }
    contextAction(SaveSong); save("T3-TAKE.mid","raw.mid");
    contextAction(ExportSong); save("studio001.mid","solo.mid");
    contextAction(ExportAll); save("studio002.mid","band.mid");
    tap(46); step(0);
    Pattern& p=studio.pattern();
    p.resize(8); p.in=1; p.out=4;
    p.steps[0].put(51,110,120); p.steps[0].put(55,97,240);
    p.steps[2].ccOn=1; p.steps[2].cc=74; p.steps[2].value=95;
    p.steps[6].put(64,92,120);
    contextAction(ExportSong); save("studio003.mid","pattern.mid");
    // Open the multitrack export on a cold project, then preserve its channels.
    start(); fileOpRun(ImportSong,"studio002.mid");
    assert(studio.dirty() && !studio.running);
    for (int i=0;i<Tracks;++i) {
        const Track& t=studio.song.tracks[i];
        assert(t.channel==15-i && t.take.count==3 && t.take.points[1].a==62+3*i &&
               t.take.points[1].time==u32(i*30000) && t.take.points[2].b==64+i);
    }
    test::files.clear();
}
static void browserTests() {
    browserExchange();
    start(); test::files.clear();
    FileDesk& f=studio.files;
    Track& t=studio.track();
    Track& other=studio.song.tracks[1];
    other.channel=13; other.route.inLink=1;
    t.cc[0]=42; t.value[0]=121; t.route.source[0]=24;
    contextAction(SaveSong); assert(test::files.count("T1-CC.ctl") && studio.dirty());
    tap(T2); step(0);
    contextAction(LoadSong,"T1-CC.ctl");
    assert(other.cc[0]==42 && other.value[0]==121 && other.route.source[0]==24);
    assert(other.channel==13 && other.route.inLink==1 && t.channel==0);
    shifted(20); step(0); assert(studio.page==Live);
    tap(T1); tap(17); turn(0,3); turn(2,2); tap(Click+3); step(0);
    assert(t.arp.hold && t.arp.octaves==3 && !t.arp.enabled);
    contextAction(SaveSong); assert(test::files.count("T1-ARP.arp"));
    tap(T2); step(0); other.arp.enabled=1;
    contextAction(LoadSong,"T1-ARP.arp");
    assert(other.arp.hold && other.arp.octaves==3 && other.arp.enabled && f.count==1);
    tap(T1); tap(18); turn(0,1); turn(1,1); turn(2,-1); turn(3,97); step(0);
    contextAction(SaveSong); assert(test::files.count("T1-C02.chd"));
    contextAction(SaveBank); assert(test::files.count("T1-BANK.chb"));
    tap(T2); step(0); other.chord.enabled=1;
    contextAction(LoadSong,"T1-C02.chd");
    assert(f.count==2 && !other.chord.selected && other.chord.current().inversion==1 &&
           other.chord.current().octave==-1 && other.chord.current().velocity==97);
    contextAction(LoadSong,"T1-BANK.chb");
    assert(other.chord.enabled && other.chord.selected==1 && other.chord.current().velocity==97);
    tap(T1); tap(46); turn(3,3); turn(0,6); tap(39); tap(41); step(0);
    Pattern& p=t.patterns.current();
    p.steps[6].chance=75; p.steps[6].micro=13; p.in=4; p.out=10;
    t.patterns.banks[7].steps[0].put(68,94);
    tap(16); turn(0,1); step(0);
    unsigned cursor=studio.roll.time;
    contextAction(SaveSong); assert(test::files.count("T1-P04.seq"));
    contextAction(SaveBank); assert(test::files.count("T1-BANK.sqb"));
    shifted(20); step(0); assert(studio.page==Editor && studio.roll.time==cursor);
    tap(16); turn(3,-1); step(0);
    contextAction(SaveSong); assert(test::files.count("T1-P03.seq"));
    chooseAction(LoadSong); assert(f.count==3);
    chooseFile("T1-P04.seq"); tap(T2); step(0);
    assert(studio.active==1 && sameName(f.selected(),"T1-P04.seq"));
    redAction();
    assert(!other.patterns.selected && other.patterns.current().in==4 && other.patterns.current().out==10);
    assert(other.patterns.current().steps[6].count==2 && other.patterns.current().steps[6].chance==75 &&
           other.patterns.current().steps[6].micro==13 && !other.patterns.banks[7].steps[0].count);
    chooseFile("T1-BANK.sqb"); tap(Click+3); step(0);
    assert(f.confirm && test::textIs("REPLACE ALL 8 PATTERNS?"));
    tap(T1); step(0); assert(!f.confirm && t.patterns.selected==2);
    tap(T2); step(0); redAction();
    assert(other.patterns.selected==3 && other.patterns.banks[7].steps[0].tones[0].pitch==68);
    assert(other.channel==13 && t.patterns.selected==2 && p.steps[6].chance==75);
    shifted(20); step(0); assert(studio.page==Sequencer);
    other.patterns.current().steps[6].chance=100;
    other.patterns.current().steps[6].micro=0;
    contextAction(ExportSong); assert(test::files.count("studio001.mid"));
    shifted(20); turn(3,1); step(0);
    contextAction(ImportSong,"studio001.mid"); assert(other.patterns.selected==4);
    assert(studio.pattern().steps[6].count==2 && p.steps[6].chance==75 && !t.take.count);
    test::files["messy.mid"]=trackFile({0,0x90,50,82,3,0xe0,0,96,60,0x80,50,64,0,0xff,47,0});
    shifted(20); shifted(20); step(0);
    chooseAction(ImportSong); chooseFile("messy.mid");
    tap(Click+3); step(0);
    assert(f.confirm && f.lossPrompt && f.details.n>5 && studio.pattern().steps[6].count==2);
    step(6000); tap(Stop); step(0); assert(!f.confirm && studio.pattern().steps[6].count==2);
    redAction(); assert(studio.pattern().steps[0].tones[0].pitch==50);
    tap(47); tap(T1); step(0);
    for (int j=0;j<Tracks;++j) {
        Take& a=studio.song.tracks[j].take;
        a.duration=2*Beat;
        a.insert(Point{Beat,0x90,u8(52+j),87,0});
        a.insert(Point{Beat+30000,0x80,u8(52+j),64,0});
    }
    t.transpose=7; t.source=PatternOnly;
    contextAction(SaveSong); assert(test::files.count("T1-TAKE.mid"));
    contextAction(ExportSong); contextAction(ExportAll);
    assert(test::files.count("studio002.mid") && test::files.count("studio003.mid"));
    DiskWorkspace& w=*workspace();
    auto decode=[&](const char* name) {
        auto& bytes=test::files[name];
        assert(w.reader.read(bytes.data(),unsigned(bytes.size()),w.staged)==MidiOk);
    };
    decode("studio002.mid"); assert(w.reader.parts==1 && w.staged.tracks[0].take.points[0].a==59);
    decode("studio003.mid"); assert(w.reader.parts==4 && w.reader.format==1 && w.reader.tracks==5);
    t.take.reset(); contextAction(LoadSong,"T1-TAKE.mid");
    assert(t.take.count==2 && t.take.points[0].a==52 && t.source==PatternOnly && other.take.points[0].a==53);
    shifted(20); tap(Play); step(0); step(500);
    assert(studio.out.refs[0][59] && !studio.out.refs[13][53]);
    tap(Stop); tap(16); step(0); assert(studio.page==Editor);
    tool(SelectAll); assert(studio.roll.selected==1); turn(1,1); step(0); assert(t.take.points[0].a==53);
    contextAction(SaveAs); assert(f.confirm==false);
    chooseAction(CopySong); chooseFile("T1-TAKE.mid");
    turn(2,1); turn(3,1); redAction();
    assert(test::files.count("T2-TAKE.mid"));
    chooseAction(NameSong); chooseFile("T2-TAKE.mid"); turn(3,1); redAction();
    assert(!test::files.count("T2-TAKE.mid") && test::files.count("U2-TAKE.mid"));
    chooseAction(EraseSong); chooseFile("U2-TAKE.mid"); tap(Click+3); step(0);
    assert(f.confirm); unsigned before=test::removes;
    test::frame.disk=1; step(0);
    assert(!f.confirm && test::removes==before && test::files.count("U2-TAKE.mid"));
    test::frame.disk=0; test::files.clear();
    std::puts("PASS browser: type filters, all eight extensions, tracks, loops, bank confirmations, SMF, loss warning and disk cancel");
}
