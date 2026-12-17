// SPDX-License-Identifier: MIT
#pragma once
#include "take.hpp"
namespace msf {
// One key owns a separate set of output voices. MIDI 1.0 has no per-note
// identifier, so shared pitches keep a reference until the last release.
struct ManualKeys {
    Voice keys[Keys][128];
    u32 pedals[Keys],down;
    u8 held[128];
    bool paused,done;
    bool pressed(int k) const { return (down&(1u<<k))!=0; }
    void attack(Output& out,int k,unsigned addr,int pitch,int velocity) {
        if (pitch<0 || pitch>127 || addr>=Addresses) return;
        Voice& v=keys[k][pitch];
        if (v.dest) return; // identical pitches within one onset
        Port& port=out.bus(addr);
        unsigned ch=addr&15;
        if (held[pitch] && port.refs[ch][pitch]==held[pitch]) {
            // Alternating fingers on a repeated pitch must give another
            // attack with the new velocity. Do not retrigger a thru voice.
            out.message(0x80,addr,pitch,64);
            out.message(0x90,addr,pitch,velocity);
        }
        out.on(v,addr,pitch,velocity);
        if (v.dest) ++held[pitch];
    }
    void release(Output& out,int k) {
        if (!pressed(k)) return;
        down&=~(1u<<k);
        for (int p=0;p<128;++p) {
            Voice& v=keys[k][p];
            if (!v.dest) continue;
            out.off(v);
            if (held[p]) --held[p];
        }
        out.lift(pedals[k]);
    }
    void releaseAll(Output& out) {
        for (int k=0;down && k<Keys;++k) release(out,k);
    }
};
} // namespace msf
