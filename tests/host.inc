static bool delivered(const std::vector<unsigned>& stream,unsigned word) {
    return std::find(stream.begin(),stream.end(),word)!=stream.end();
}
static void hostTests() {
    start();
    test::host=3; step(); step();
    assert(studio.out.online && studio.out.second.online && studio.out.link==Host1);
    openRouting(); step(0); assert(test::textIs("H1"));
    tap(Left); tap(T2); turn(1,1); turn(2,2); step(0);
    assert(studio.track().bus && studio.song.sync==3 && test::textIs("B HOST2"));
    tap(Right); turn(1,14); step(0); assert(test::textIs("H2"));
    tap(T1); turn(1,15); tap(45); key(39); tap(T2); key(40); step(0);
    assert(delivered(test::portA,packet(0x9f,53,100)));
    assert(delivered(test::portB,packet(0x9f,55,100)));
    assert(!delivered(test::portB,packet(0x9f,53,100)) && test::sent.empty());
    key(Mic); turn(1,1); key(Shift); turn(3,1); key(Shift,OP1F_UP); step(0);
    assert(delivered(test::portB,packet(0xbf,64,127)) && delivered(test::portB,packet(0xbf,71,65)));
    assert(delivered(test::portB,packet(0xef,0,66)) && delivered(test::portB,packet(0xef,0,64)));
    openRouting(); turn(3,-1); key(40,OP1F_UP); key(Mic,OP1F_UP); step(0);
    assert(delivered(test::portB,packet(0x8f,55,64)) && delivered(test::portB,packet(0xbf,64,0)));
    key(39,OP1F_UP); turn(3,1); tap(Tempo); tap(Click+1); tap(Play); step(0); step(125);
    tap(Stop); shifted(Play); tap(Stop); step(0);
    for (auto dest:{&test::portA,&test::portB}) {
        assert(delivered(*dest,0xfa0f) && delivered(*dest,0xfc0f) && delivered(*dest,0xfb0f));
        assert(std::count(dest->begin(),dest->end(),0xf80f)==6);
    }
    test::portA.clear(); test::portB.clear();
    tap(45); test::queued[2]=8192-512;
    key(39); tap(T1); key(40); step(0);
    assert(test::portA.size()==1 && test::portB.empty() && studio.out.second.head!=studio.out.second.tail);
    test::queued[2]=0; test::stalled=1u<<Host2; step(0);
    assert(test::portB.empty());
    test::stalled=0; step(0);
    assert(test::portB.size()==1);
    test::host=1; step(); assert(studio.out.second.pending && !studio.out.second.online);
    assert(delivered(test::portA,packet(0x8f,55,64)));
    test::host=3; step(); assert(delivered(test::portB,packet(0xbf,123,0)));
    test::portA.clear(); test::portB.clear();
    openRouting(); tap(T2); // LIVE Setup opens the channel tab
    turn(0,14); tap(Click+2); step(0);
    assert(studio.track().input==15 && studio.track().route.thru);
    const u32 batch[]={packet(0x9f,60,106),packet(0xbf,1,112),packet(0xcf,55),
                       packet(0xdf,99),packet(0xaf,60,70),packet(0xef,16,75),packet(0x8f,60,55)};
    msf_usb_filter(0x10001,batch,sizeof batch); step(0);
    assert(test::portA.empty() && test::portB.size()==7);
    for (unsigned i=0;i<7;++i) assert(test::portB[i]==batch[i]);
    // The device ring must never receive a host queue after a role swap.
    test::stalled=1u<<Host2; tap(45); key(39); step(0); test::host=0; test::stalled=0; step(); step();
    assert(test::sent.empty() && !studio.out.second.online);
    test::put[0]=0xffffffffu;
    tap(T1); tap(41); step(0); assert(sent(packet(0x9f,57,100)) && sent(packet(0x8f,57,64)));
    start();
    test::host=3; step(); step(); openRouting(); tap(Left); tap(Click+1); tap(Click+2); step(0);
    assert(studio.track().bus && studio.song.sync==2);
    test::files.clear();
    fileOpRun(SaveSong); start(); fileOpRun(LoadSong);
    assert(studio.track().bus && studio.song.sync==2 && studio.out.sync==2);
    DiskWorkspace& w=*workspace();
    u32 n=w.encode(studio.song,studio.song.name,0,1);
    assert(n && w.decode(n,0)==Valid && w.staged.tracks[0].bus);
    // Construct an earlier record without the v2 bus extension.
    w.stream.at=HeaderSize; w.stream.reading=true; w.stream.end=n; w.stream.ok=true;
    w.staged.init(); w.stream.body(w.staged,w.staged.name,1);
    assert(w.stream.ok); n=w.stream.at;
    w.data[4]=1; putLE(w.data+8,n); putLE(w.data+20,checksum(w.data,n));
    assert(w.decode(n,0)==Valid && w.staged.sync==1 && !w.staged.tracks[0].bus);
    std::puts("PASS USB host: A/B channel 16, full duplex, independent queues, role swap, v1 migration");
}
