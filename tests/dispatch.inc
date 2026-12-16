static void dispatch(u8 status,u8 a,u8 b) {
    u8 msg[16]={status,a,b};
    msf_channel_filter(msg);
}
static void dispatchTests() {
    reset(); step();
    dispatch(0x90,60,101);
    assert(test::passed==1 && device.read==device.write);
    start(); test::dispatcher=true;
    openRouting(); step(0); assert(studio.osAvailable && studio.inputAvailable);
    tap(Click+2); turn(1,1); step(0);
    dispatch(0x90,63,94); inject(0x90,63,103); step(0);
    assert(nSent(packet(0x91,63,94))==1 && studio.out.refs[1][63]==2);
    dispatch(0x80,63,7); step(0); assert(studio.out.refs[1][63]==1);
    inject(0x90,63,0); step(0); assert(sent(packet(0x81,63,0)));
    dispatch(0xfa,0,0); dispatch(0x90,60,129); dispatch(0x01,0,0);
    assert(test::passed==3 && test::passedStatus==1);
    tap(Click+1); step(0); assert(studio.track().route.inLink==1);
    dispatch(0x90,33,1); step(0); assert(!sent(packet(0x91,33,1)));
    tap(Click+1); step(0); assert(studio.track().route.inLink==2);
    inject(0x90,44,55); step(0); assert(!sent(packet(0x91,44,55)));
    tap(Rec); step(0);
    dispatch(0xc0,109,255); dispatch(0xd0,14,255); dispatch(0xb0,88,77);
    dispatch(0x90,74,110); step(30); dispatch(0xe0,54,23); dispatch(0x80,74,81);
    tap(Stop); step(0);
    assert(studio.track().take.count==6 && studio.router.lastSource==1);
    assert(sent(packet(0xc1,109)) && sent(packet(0xd1,14)) && sent(packet(0xb1,88,77)));
    assert(sent(packet(0xe1,54,23)) && sent(packet(0x81,74,81)));
    test::files.clear(); fileOpRun(SaveSong); start(); fileOpRun(LoadSong);
    assert(studio.track().route.inLink==2);
    chord(); dispatch(0x90,62,2); assert(test::passed==1);
    std::puts("PASS dispatch: OS, USB, filters, disjoint note owners, system pass-through and record");
}
