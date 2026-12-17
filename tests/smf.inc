#include <cstdlib>
static void sizeBE(std::vector<u8>& v,u32 n) {
    for (int j=3;j>=0;--j) v.push_back(u8(n>>(8*j)));
}
static std::vector<u8> trackFile(std::vector<u8> voice,u16 division=480) {
    std::vector<u8> data;
    sizeBE(data,SmfHeader); sizeBE(data,6);
    data.insert(data.end(),{0,0,0,1,u8(division>>8),u8(division)});
    sizeBE(data,SmfTrack); sizeBE(data,voice.size());
    data.insert(data.end(),voice.begin(),voice.end());
    return data;
}
static SmfResult readTrack(std::vector<u8> bytes,u16 division=480,int filter=0) {
    auto data=trackFile(bytes,division);
    DiskWorkspace& w=*workspace();
    return w.reader.read(data.data(),data.size(),w.staged,filter);
}
static void independentMidi(DiskWorkspace& w) {
    const char* dir=std::getenv("MSF_INTEROP");
    if (!dir) return;
    std::string base=std::string(dir)+"/";
    FILE* file=std::fopen((base+"input.mid").c_str(),"rb");
    assert(file);
    size_t n=std::fread(w.data,1,MaxFile,file);
    assert(std::fclose(file)==0 && n>32);
    assert(w.reader.read(w.data,n,w.staged)==MidiOk);
    assert(w.staged.bpm==120 && w.reader.parts==2 && !w.reader.repaired);
    Track& a=w.staged.tracks[0]; Track& b=w.staged.tracks[1];
    assert(a.channel==15 && b.channel==2 && a.take.count==6 && b.take.count==6);
    assert(a.take.points[2].time==Beat && a.take.points[3].time==3u*Beat);
    assert(b.take.points[0].type==0xc0 && b.take.points[3].type==0xa0);
    for (int format=0;format<=1;++format) {
        u32 length=w.writer.write(w.staged,w.data,MaxFile,format);
        assert(length);
        FILE* f=std::fopen((base+(format?"out1.mid":"out0.mid")).c_str(),"wb");
        assert(f && std::fwrite(w.data,1,length,f)==length);
        assert(std::fclose(f)==0);
    }
}
static void smfTests() {
    start();
    DiskWorkspace& w=*workspace();
    auto& song=w.staged;
    const std::vector<u8> phrase={0,0x93,60,101, 0,64,86, 0x83,96,60,0, 0,64,0, 0,0xff,47,0};
    assert(readTrack(phrase)==MidiOk);
    const Take& take=song.tracks[0].take;
    assert(song.tracks[0].channel==3 && take.count==4 && take.points[2].time==Beat);
    assert(take.points[1].a==64 && take.points[3].release() && take.duration==Beat);
    assert(readTrack(phrase,480,3)==NoMusic);
    // 24 frames per second, 20 ticks per frame, 480 ticks = 1 second.
    assert(readTrack(phrase,0xe814)==MidiOk && take.duration==2u*Beat);
    assert(readTrack(phrase,0xe914)==BadHeader);
    assert(readTrack({0,0x90,60,90, 1,0xff,47,0})==MidiOk && w.reader.repaired==1);
    assert(take.count==2 && take.points[1].release());
    assert(readTrack({0,0xf0,4,0x7d,4,20,0xf7, 0,0xb0,1,67, 0,0xff,47,0})==MidiOk);
    assert(take.count==1 && take.points[0].type==0xb0);
    assert(readTrack({0,0x90,128,45, 0,0xff,47,0})==BadData);
    assert(readTrack({0,60,17,0,0xff,47,0})==BadData);
    assert(readTrack({0,0xc0,10})==BadTrack);
    assert(readTrack({0,0xf0,43,0xf7})==BadData);
    assert(readTrack({0x81,0x80,0x80,0x80,0,0xc0,10,0,0xff,47,0})==BadData);
    assert(readTrack({0,0xff,81,3,0,0,0, 0,0xff,47,0})==BadData);
    assert(readTrack({0,0xc0,1,0,0xc1,2,0,0xc2,3,0,0xc3,4,0,0xc4,5,0,0xff,47,0})==Complex);
    assert(readTrack({0,0xc0,1,0,0xc1,2,0,0xc2,3,0,0xc3,4,0,0xc4,5,0,0xff,47,0},96,5)==MidiOk);
    assert(take.count==1 && take.points[0].a==5);
    assert(readTrack({0xff,0xff,0xff,0x7f,0x90,1,7,0,0xff,47,0})==TooLong);
    std::vector<u8> flood;
    for (int n=0;n<Events+1;++n) flood.insert(flood.end(),{0,0xb0,1,32});
    flood.insert(flood.end(),{0,0xff,47,0});
    assert(readTrack(flood)==TooFull);
    auto file=trackFile(phrase);
    for (unsigned n=0;n<file.size();++n) assert(w.reader.read(file.data(),n,song)!=MidiOk);
    file[9]=2; assert(w.reader.read(file.data(),file.size(),song)==WrongFormat);
    TempoMap tempo={}; tempo.init(32767);
    assert(tempo.add(32767,800000)); assert(tempo.add(16384,1000000));
    assert(tempo.resolve(song) && tempo.convert(0)==0);
    assert(tempo.convert(32767)>=179990 && tempo.convert(32767)<180010);
    assert(tempo.convert(2*32767)==tempo.convert(32767)+192000);
    populate(studio.song);
    assert(w.renderer.render(studio.song,song,ExportTakes,1)==MidiOk);
    assert(song.tracks[0].take.points[0].a==36);
    assert(!w.writer.write(song,w.data,19,1));
    for (int type=0;type<=1;++type) {
        u32 bytes=w.writer.write(song,w.data,MaxFile,type);
        assert(bytes && w.reader.read(w.data,bytes,song)==MidiOk && song.bpm==147);
        for (int i=0;i<Tracks;++i) {
            assert(song.tracks[i].channel==15-i && song.tracks[i].take.points[0].a==36+2*i);
            assert(song.tracks[i].take.points[3].b==96);
        }
    }
    start(); studio.track().source=Together; studio.step().put(56,102); studio.step().repeat=2;
    studio.step().ccOn=1; studio.step().cc=17; studio.step().value=90;
    assert(w.renderer.render(studio.song,song,ExportSequence,2)==MidiOk);
    assert(take.count==12 && take.points[0].type==0xb0 && take.points[1].time==0);
    assert(take.points[4].time==15000 && take.points[7].time==Bar);
    assert(test::sent.empty() && !studio.running && !studio.lanes[0].next);
    studio.track().take.insert(Point{10,0x90,70,100,0});
    studio.track().take.insert(Point{100,0x80,70,20,0});
    studio.track().take.duration=Bar; studio.track().take.loop=1;
    assert(w.renderer.render(studio.song,song,ExportMix,2)==MidiOk && take.count==16);
    studio.track().source=TakeOnly;
    assert(w.renderer.render(studio.song,song,ExportMix,2)==MidiOk && take.count==4);
    studio.track().mute=1;
    assert(w.renderer.render(studio.song,song,ExportMix,2)==NoMusic);
    studio.track().mute=0; studio.pattern().length=1; studio.pattern().rate=8;
    assert(w.renderer.render(studio.song,song,ExportSequence,128)==TooFull);
    test::files.clear();
    test::files["demo.MIDI"]=trackFile(phrase); test::files["text.txt"]={1,2,3};
    test::files["broken.mid"]={1,2,3}; test::files["studio001.mid"]={1,2,3};
    tap(47); shifted(20); step(0); chooseAction(LoadSong);
    assert(test::textIs("REC FILES") && studio.files.count==3);
    tap(Click+3); tap(Click+3); step(0);
    assert(test::textIs("BAD MIDI HEADER") && studio.track().take.count==2);
    shifted(20); shifted(16); tap(Right); turn(0,4); shifted(16);
    tap(T4); shifted(20); step(0); chooseAction(LoadSong);
    chooseFile("demo.MIDI"); tap(Click+3); step(0);
    assert(studio.dirty() && !studio.files.confirm && studio.files.filter==4);
    assert(studio.active==3 && studio.track().take.count==4 && studio.song.tracks[0].take.count==2);
    tap(Click+3); step(0);
    assert(test::textIs("REPLACE CURRENT TAKE?") && studio.files.confirm);
    tap(Stop); step(0);
    assert(!studio.files.confirm && studio.track().take.count==4);
    tap(20); step(0); chooseAction(ImportSong); chooseFile("demo.MIDI"); tap(Click+3); step(0);
    assert(test::textIs("DISCARD UNSAVED CHANGES?") && studio.active==3);
    tap(Click+3); step(0);
    assert(studio.active==0 && studio.track().take.count==4 && studio.track().channel==3);
    assert(!studio.song.tracks[3].take.count && studio.track().source==TakeOnly);
    chooseAction(ExportAll); tap(Click+3); step(0);
    assert(test::files["studio001.mid"].size()==3 && test::files["studio002.mid"].size()>60);
    assert(test::textIs("EXPORTED studio002.mid"));
    tap(19); shifted(16); tap(Left); turn(1,-1); shifted(16); tap(20); step(0);
    chooseAction(ExportAll); tap(Click+3); step(0);
    assert(test::files["studio003.mid"][9]==0 && test::files["studio002.mid"][9]==1);
    test::files["studio004.mid"]={0,1};
    tap(Click+3); step(0);
    assert(test::textIs("NAME IN USE") && test::files["studio004.mid"].size()==2);
    for (int i=0;i<130;++i) test::files["a"+std::to_string(i)+".mid"]={1};
    test::files["Studio005.MID"]={1,2};
    chooseAction(ImportSong); assert(studio.files.count==137);
    chooseFile("Studio005.MID"); chooseAction(ExportAll);
    assert(sameName(studio.files.target.data,"studio006.mid"));
    tap(Click+3); step(0);
    assert(test::files["studio006.mid"].size()>60 && test::files["Studio005.MID"].size()==2);
    tap(20); tap(45); shifted(20); shifted(20); step(0); assert(test::textIs("LIVE PLAY"));
    independentMidi(w);
    std::puts("PASS SMF: format 0/1, VLQ, running status, PPQ/SMPTE, tempo map, limits, import, render, export");
}
