// SPDX-License-Identifier: MIT
#ifdef NDEBUG
#error Host tests require active assertions
#endif
#define MSF_TEST 1
#include "../src/adapter.cpp"
#include <algorithm>
using namespace msf;

static void reset() {
    clear(studio);
    clear(device);
    clear(test::frame);
    test::usb = test::acceptOpen = test::stage = true;
    test::busy = test::field = false;
    test::native.clear();
    test::host=test::stalled=0;
    test::dispatcher=false; test::passed=test::passedStatus=0;
    clear(test::put); clear(test::queued);
    test::portA.clear(); test::portB.clear();
    test::sent.clear();
    test::labels.clear();
    test::show = test::close = 0;
    test::frame.canvas = &test::frame;
}
static void step(unsigned elapsed = 16) {
    test::frame.ms += elapsed;
    ++test::frame.frame;
    test::labels.clear();
    ++test::drawing;
    msf_frame(&test::frame);
    --test::drawing;
    assert(!test::locked);
}
static int key(unsigned k,unsigned what=OP1F_DOWN,int value=100,bool shift=false) {
    unsigned record[4] = {k,unsigned(value),0,0};
    Op1fInput e={sizeof(Op1fInput),what,k,what==OP1F_TURN ? value : 0,0,0,shift,
                 test::frame.page==card,(what==OP1F_DOWN || what==OP1F_DOWN_SHIFT) ? record : nullptr,0};
    const int result = msf_input(&e);
    assert(!test::locked);
    return result;
}
static void chord() {
    const bool mine = test::frame.page == card;
    assert(key(Shift)==(mine ? 1 : 0));
    assert(key(Press,OP1F_DOWN_SHIFT,127,true)==(mine ? 1 : OP1F_SEEN));
    assert(key(Press+3,OP1F_DOWN_SHIFT,127,true)==1);
    key(Press+3,OP1F_UP,0,true);
    assert(key(Click+3,OP1F_DOWN_SHIFT,127,true)==1);
    key(Click+3,OP1F_UP,0,true);
    key(Press,OP1F_UP,0,true);
    assert(key(Click,OP1F_DOWN_SHIFT,127,true)==1);
    key(Click,OP1F_UP,0,true);
    key(Shift,OP1F_UP);
}
static void start() {
    reset(); step(); chord();
    assert(test::show==1 && device.opening && !device.active);
    test::frame.page = card; step();
    assert(device.visible && device.active && test::textIs("LIVE PLAY"));
}
static bool sent(unsigned word) {
    return std::find(test::sent.begin(),test::sent.end(),word)!=test::sent.end();
}
static void lifecycle() {
    reset(); step();
    assert(!device.active && test::labels.empty());
    for (int k=0; k<=64; ++k) assert(key(k)==0);
    assert(key(Drop,OP1F_DOWN_SHIFT,127,true)==0); // RUN4 owns this gesture
    assert(!test::show);
    test::acceptOpen = false;
    chord(); step(); assert(!device.active && !device.opening);
    start();
    for (unsigned i=0; i<=64; ++i) {
        if (i==Shift || i==Press) continue;
        assert(key(i)==1);
        assert(key(i,OP1F_UP)==1);
    }
    for (unsigned i=0; i<4; ++i) assert(key(i,OP1F_TURN,1024)==1);
    assert(!test::close);
    start();
    key(39); step(); assert(sent(packet(0x90,53,100)));
    chord(); assert(test::close==1);
    test::frame.page=nullptr; step();
    assert(!device.active && !device.visible && test::labels.empty());
    assert(sent(packet(0x80,53,64)) && sent(packet(0xb0,123,0)));
    key(39,OP1F_UP); assert(key(39)==0);
    assert(key(Drop,OP1F_DOWN_SHIFT,127,true)==0);
    Op1fCard other = {9};
    test::frame.page=&other; step();
    assert(!key(Press,OP1F_DOWN_SHIFT,127,true));
    assert(!key(Click+3,OP1F_DOWN_SHIFT,127,true));
    assert(!device.mods);
    start();
    key(39); step();
    test::frame.disk=1; step();
    assert(!device.active && !device.visible && test::labels.empty() && test::close);
    start();
    key(39); step();
    test::frame.canvas=nullptr; step();
    assert(!device.active && sent(packet(0x80,53,64)));
    start();
    test::stage=false; step();
    assert(!device.active && test::close);
    reset(); step(); chord();
    for (int i=0; i<6; ++i) step();
    assert(!device.active && !device.opening && key(39)==0);
}
static void audio() {
    start();
    int left[64],right[64];
    std::fill_n(left,64,1000); std::fill_n(right,64,-1000);
    Op1fBlock block={sizeof(Op1fBlock),0,0,64,left,right,0,0,0};
    const unsigned before=device.tick;
    for (int i=0; i<441; ++i) msf_block(&block);
    assert(device.tick-before==640);
    for (int i=0;i<64;++i) assert(!left[i] && !right[i]);
    test::frame.page=nullptr; step();
    left[7]=7; right[2]=-2;
    msf_block(&block); assert(left[7]==7 && right[2]==-2);
}
static void keyboard() {
    start();
    const unsigned keys[]={39,13,40,14,41,15,42,28,32,29,22,30,31,23,48,24,49,25,50,51,26,52,27,53};
    for (int n=0;n<24;++n) { assert(pitchIndex(keys[n])==n); key(keys[n],OP1F_DOWN,65+n); }
    step();
    assert(test::sent.size()==24);
    for (int n=0;n<24;++n) assert(test::sent[n]==packet(0x90,53+n,65+n));
    key(Right); key(T4); key(Right);
    for (int n=0;n<24;++n) key(keys[n],OP1F_UP);
    step(); assert(test::sent.size()==48);
    for (int n=0;n<24;++n) assert(test::sent[n+24]==packet(0x80,53+n,64));
    key(39); key(Mic); key(T2); key(40); key(T3); key(41); step();
    assert(sent(packet(0x93,65,100)) && sent(packet(0x91,55,100)) && sent(packet(0x92,57,100)));
    key(Mic,OP1F_UP); key(Help); key(39,OP1F_UP); step();
    assert(sent(packet(0xb3,64,0)) && sent(packet(0x83,65,64)) && test::textIs("HELP"));
    key(Stop); step(); assert(sent(packet(0x81,55,64)) && sent(packet(0x82,57,64)));
}
static void routing() {
    start();
    key(0,OP1F_TURN,320); key(0,OP1F_TURN,704); step();
    assert(sent(packet(0xb0,74,65)));
    key(16,OP1F_DOWN_SHIFT,127,true); key(1,OP1F_TURN,20000); key(45); step(); assert(studio.track().channel==15);
    key(Shift); key(3,OP1F_TURN,-1024); key(Shift,OP1F_UP); step();
    assert(sent(packet(0xef,0,62)) && sent(packet(0xef,0,64)));
    Voice v={},w={};
    test::sent.clear();
    studio.out.on(v,5,72,97); studio.out.on(w,5,72,100);
    studio.out.off(v); studio.out.flush(); assert(test::sent.size()==1);
    studio.out.off(w); studio.out.flush(); assert(test::sent.size()==2);
    assert(test::sent[1]==packet(0x85,72,64));
    key(Mixer); key(T1); key(0,OP1F_TURN,1024); key(39); step();
    assert(studio.track().mute && !sent(packet(0x9f,53,100)));
}
static void failures() {
    start();
    key(39); step();
    test::usb=false; step();
    assert(!studio.out.online && studio.out.pending);
    test::usb=true; step(); assert(sent(packet(0xb0,123,0)));
    key(39); step(); test::busy=true; key(39,OP1F_UP); step();
    assert(studio.out.tail!=studio.out.head); test::busy=false; step();
    assert(sent(packet(0x80,53,64)));
    key(39); step();
    for(int i=0;i<Device::Capacity*2;++i) key(1,OP1F_TURN,9);
    key(39,OP1F_UP); step();
    assert(device.lost && !studio.keyDown[0] && studio.out.tail==studio.out.head);
    for (int i=0;i<5000;++i) studio.out.cc(0,1,1);
    assert(studio.out.fault);
    step(); step(); assert(!studio.out.fault && studio.out.tail==studio.out.head);
    start(); test::usb=false; step();
    key(39); step(); assert(studio.keyDown[0] && test::sent.empty());
    key(39,OP1F_UP); step(); assert(!studio.keyDown[0]);
}
static void shifted(unsigned k) { key(k,OP1F_DOWN_SHIFT,127,true); }
static void tap(unsigned k) { key(k); key(k,OP1F_UP); }
static void turn(int k,int d,bool shift=false) { key(k,OP1F_TURN,1024*d,shift); }
static void performanceMode(unsigned sources) {
    tap(19); step(0);
    for (auto& t:studio.song.tracks) t.source=sources;
}
static void openRouting() { shifted(16); }
#include "sequence.inc"
#include "recorder.inc"
#include "routing.inc"
#include "playback.inc"
#include "roll.inc"
#include "projects.inc"
#include "host.inc"
#include "dispatch.inc"
#include "harmony.inc"
#include "smf.inc"
#include "load.inc"
#include "engines.inc"
#include "navigation.inc"
#include "setup.inc"
#include "protection.inc"
#include "interface.inc"
#include "session.inc"
#include "ranges.inc"
#include "objects.inc"
#include "named.inc"
#include "browser.inc"
#include "dj.inc"
#include "record_session.inc"
#include "transitions.inc"
int main() {
    lifecycle(); audio(); keyboard(); routing(); failures(); sequenceTests(); recorderTests(); routingTests();
    sourceTests(); transportTests(); rollTests(); projectTests(); hostTests(); dispatchTests(); harmonyTests(); smfTests();
    trackIsolation(); fourTrackLoad(); engineTests(); navigationTests(); setupTests(); toolTests(); protectionTests();
    interfaceTests(); sessionTests(); rangeTests(); objectTests(); namedTests(); browserTests(); djTests();
    mixedArmSession(); recordFocus(); gestureMatrix(); modeMatrix(); repeatedRelease(); syncRecording(); editorIsolation();
    std::puts("PASS controller: lifecycle, audio gate, 24 keys, routing, failure recovery");
    return 0;
}
