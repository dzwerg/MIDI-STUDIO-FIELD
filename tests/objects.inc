// SPDX-License-Identifier: MIT
static void objectTests() {
    start();
    DiskWorkspace& w=*workspace();
    Project& song=studio.song;
    Track& t=song.tracks[0];
    Track& u=song.tracks[1];
    t.patterns.selected=3;
    Pattern& p=t.patterns.current();
    p.swing=36; p.in=1; p.out=7;
    Step& s=p.steps[5];
    s.micro=-12; s.chance=69; s.repeat=4; s.gate=22; s.tie=1;
    s.ccOn=1; s.cc=47; s.value=10;
    s.put(67,107,361); s.put(78,2,1000);
    t.patterns.banks[7].steps[63].put(51,39);
    t.chord.selected=6;
    Shape& sh=t.chord.current();
    sh.reference=44; sh.inversion=-1; sh.velocity=106; sh.transpose=5; sh.octave=-2;
    t.chord.shapes[7].append(-12);
    t.arp.order=Played; t.arp.rate=1; t.arp.gate=79; t.arp.hold=1;
    t.arp.octaves=4; t.arp.swing=48;
    t.cc[3]=43; t.value[3]=113; t.route.source[3]=33;
    for (int kind:{SeqFile,SeqBank,ArpFile,ChordFile,ChordBank,ControlFile}) {
        u.init(1); u.channel=14; u.bus=1; u.input=Omni; u.route.layer=1;
        u.arp.enabled=1; u.chord.enabled=1; u.source=Together;
        u.chord.selected=4; u.patterns.selected=5;
        u.take.duration=4*Beat;
        u.patterns.banks[1].steps[0].put(45,34);
        const u32 n=ObjectCodec::encode(w,kind,t);
        assert(n>HeaderSize && !ObjectCodec::decode(w,kind,n-1));
        assert(!ObjectCodec::decode(w,kind==SeqFile?SeqBank:SeqFile,n));
        w.data[n-1]^=1; assert(!ObjectCodec::decode(w,kind,n));
        w.data[n-1]^=1; assert(ObjectCodec::decode(w,kind,n));
        ObjectCodec::apply(kind,w.staged.tracks[0],u);
        assert(u.channel==14 && u.bus==1 && u.input==Omni && u.route.layer &&
               u.arp.enabled && u.chord.enabled && u.source==Together && u.take.duration==4*Beat);
        assert(u.patterns.selected==(kind==SeqBank?3:5));
        assert(u.patterns.banks[1].steps[0].count==(kind==SeqBank?0:1));
        assert(u.patterns.banks[7].steps[63].count==(kind==SeqBank?1:0));
        if (kind==SeqFile || kind==SeqBank) {
            assert(!SavedState::differs(p,u.patterns.current()));
        } else assert(!u.patterns.current().steps[5].count);
        assert(u.chord.selected==(kind==ChordBank?6:4));
        assert(u.chord.shapes[7].count==(kind==ChordBank?2:1));
        if (kind==ChordFile || kind==ChordBank) assert(!SavedState::differs(sh,u.chord.current()));
        else assert(!u.chord.current().velocity);
        if (kind==ControlFile) assert(u.cc[3]==43 && u.value[3]==113 && u.route.source[3]==33);
        else assert(u.cc[3]==7 && u.route.source[3]==128);
        if (kind==ArpFile) {
            assert(u.arp.order==Played && u.arp.rate==1 && u.arp.gate==79 &&
                   u.arp.hold && u.arp.octaves==4 && u.arp.swing==48);
        } else assert(u.arp.order==Rising);
        w.data[HeaderSize]=255; putLE(w.data+20,checksum(w.data,n));
        assert(!ObjectCodec::decode(w,kind,n)); // valid CRC, invalid value
    }
    assert(!ObjectCodec::encode(w,MidFile,t) && !ObjectCodec::encode(w,StudioFile,t));
    sh.inversion=10; assert(!ObjectCodec::encode(w,ChordFile,t));
    p.init(); p.resize(7); p.in=1; p.out=3;
    p.steps[0].put(59,95,160); p.steps[0].put(61,62,134);
    p.steps[4].put(74,76,80);
    p.steps[5].ccOn=1; p.steps[5].cc=43; p.steps[5].value=121;
    u.patterns.current().steps[0].put(27,101);
    w.staged.init();
    assert(w.renderer.render(song,w.staged,ExportSequence,1,0)==MidiOk);
    assert(p.loop && p.in==1 && p.out==3 && !w.staged.tracks[1].take.count);
    assert(w.staged.tracks[0].take.duration==7*30000);
    const u32 n=w.writer.write(w.staged,w.data,MaxFile,0);
    assert(n && w.reader.read(w.data,n,w.staged,0,song.bpm)==MidiOk);
    assert(w.reader.parts==1 && !w.reader.ignored && !w.reader.repaired);
    Take& a=w.staged.tracks[0].take;
    Pattern& q=w.staged.tracks[0].patterns.current();
    unsigned loss=0;
    assert(PatternImport::convert(a,q,p.rate,loss) && !loss && q.length==7);
    assert(q.steps[0].tones[1].pitch==61 && q.steps[0].tones[1].length==134 &&
           q.steps[4].tones[0].velocity==76 && q.steps[5].ccOn && q.steps[5].value==121);
    a.duration=70*30000+17;
    a.insert(Point{0,0x90,59,78,0});
    a.insert(Point{126,0x80,59,30,0});
    a.insert(Point{12500,0x90,85,33,0});
    a.insert(Point{20000,0x80,85,64,0});
    a.insert(Point{150000,0xb0,88,100,0});
    a.insert(Point{180000,0xe0,0,64,0});
    a.insert(Point{69*30000,0x90,54,93,0});
    a.insert(Point{70*30000,0x80,54,64,0});
    assert(PatternImport::convert(a,q,p.rate,loss));
    assert(loss==(TimingLoss|VoiceLoss|CcLoss|OtherLoss|LengthLoss) && q.length==Steps);
    a.reset(); assert(!PatternImport::convert(a,q,p.rate,loss));
    std::puts("PASS MSFO: six native types, validation, isolated apply, single SMF render and pattern loss flags");
}
