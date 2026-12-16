// SPDX-License-Identifier: MIT
#pragma once
#include "routing.hpp"
#include "harmony.hpp"
namespace msf {
enum Page { Live, Sequencer, Recorder, Editor, Arp, Chord, Concert, Projects, Settings, TrackList, Routing };
enum Playback { NoSource=0, PatternOnly=1, TakeOnly=2, Together=3 };
inline const char* sourceName(unsigned source) {
    static const char* const names[]={"OFF","SEQ","TAKE","BOTH"};
    return names[source&3];
}
struct TrackOptions {
    Route route;
    ArpConfig arp;
    ChordConfig chord;
    u8 input, source, bus;
    unsigned address() const { return channel+16u*bus; }
    u8 channel, mode, velocity, gate;
    i8 transpose, octave;
    u8 mute, solo, arm, enabled;
    u8 cc[4], value[4];
};
struct Track : TrackOptions {
    TrackPatterns patterns;
    Take take;
    void init(int id) {
        clear(*this);
        patterns.init();
        route.init(); arp.init(); chord.init();
        enabled = 1;
        source = NoSource;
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
struct ProjectOptions {
    u16 bpm;
    u8 port,sync,engines,manualArm;
    u8 recMode,bars,quant;
    u8 clockOut,transportOut,slave,transportIn,transportAuto;
};
struct Project : ProjectOptions {
    Track tracks[Tracks];
    char name[13];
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
// Keep a small settings snapshot. Music edits set a flag at their commit
// points. Never serialize tracks, traverse takes or touch disk to draw a star.
struct SavedState {
    ProjectOptions global;
    TrackOptions options[Tracks];
    u8 banks[Tracks];
    bool music;
    void remember(const Project& p) {
        global=p;
        for (int i=0;i<Tracks;++i) {
            options[i]=p.tracks[i];
            banks[i]=p.tracks[i].patterns.selected;
        }
        music=false;
    }
    template<class T> static bool differs(const T& a,const T& b) {
        const u8* left=reinterpret_cast<const u8*>(&a);
        const u8* right=reinterpret_cast<const u8*>(&b);
        for (unsigned i=0;i<sizeof(T);++i) if (left[i]!=right[i]) return true;
        return false;
    }
    bool changed(const Project& p) const {
        if (music || differs<ProjectOptions>(global,p)) return true;
        for (int i=0;i<Tracks;++i)
            if (banks[i]!=p.tracks[i].patterns.selected ||
                differs<TrackOptions>(options[i],p.tracks[i])) return true;
        return false;
    }
};
} // namespace msf
