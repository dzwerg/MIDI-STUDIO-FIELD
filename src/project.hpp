// SPDX-License-Identifier: MIT
#pragma once
#include "routing.hpp"
#include "harmony.hpp"
namespace msf {
enum Page { Live, Sequencer, Recorder, Editor, Arp, Chord, Routing, Projects, Settings };
enum Playback { NoSource=0, PatternOnly=1, TakeOnly=2, Together=3 };
inline const char* sourceName(unsigned source) {
    static const char* const names[]={"OFF","SEQ","REC","BOTH"};
    return names[source&3];
}
struct Track {
    TrackPatterns patterns;
    Take take;
    Route route;
    ArpConfig arp;
    ChordConfig chord;
    u8 input, source, bus;
    unsigned address() const { return channel+16u*bus; }
    u8 channel, mode, velocity, gate;
    i8 transpose, octave;
    u8 mute, solo, arm, enabled;
    u8 cc[4], value[4];
    void init(int id) {
        clear(*this);
        patterns.init();
        route.init(); arp.init(); chord.init();
        enabled = 1;
        source = Together;
        channel = input = id;
        arm = id == 0;
        gate = 80;
        static const u8 defaults[] = {74,71,1,7};
        for (int i=0; i<4; ++i) { cc[i] = defaults[i]; value[i] = i == 2 ? 0 : 64; }
    }
};
inline void copyName(char* dest,const char* src) {
    for (int i=0;i<12;++i) dest[i]=src[i];
    dest[12]=0;
}
struct Project {
    Track tracks[Tracks];
    char name[13];
    u16 bpm;
    u8 port,sync,engines,manualArm;
    u8 recMode,bars,quant;
    u8 clockOut,transportOut,slave,transportIn,transportAuto;
    void init() {
        static const char initial[]="UNTITLED    ";
        for (int i=0;i<13;++i) name[i]=initial[i];
        port=0; sync=1; engines=NoSource; manualArm=0;
        bpm = 120;
        recMode=Overdub; bars=4; quant=0;
        clockOut=transportOut=slave=transportIn=0; transportAuto=1;
        for (int i=0; i<Tracks; ++i) tracks[i].init(i);
    }
};
} // namespace msf
