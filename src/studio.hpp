// SPDX-License-Identifier: MIT
#pragma once
#include "midi.hpp"
namespace msf {
enum Page { Live, Sequencer, Recorder, Editor, Arp, Chord, Routing, Projects, Settings };
enum PlayMode { Poly, Mono, Drums };
struct Track {
    u8 channel, mode, velocity, gate;
    i8 transpose, octave;
    u8 mute, solo, arm, enabled;
    u8 cc[4], value[4];
    void init(int id) {
        clear(*this);
        enabled = 1;
        channel = id;
        arm = id == 0;
        gate = 80;
        static const u8 defaults[] = {74,71,1,7};
        for (int i=0; i<4; ++i) { cc[i] = defaults[i]; value[i] = i == 2 ? 0 : 64; }
    }
};
struct Project {
    Track tracks[Tracks];
    u16 bpm;
    void init() {
        bpm = 120;
        for (int i=0; i<Tracks; ++i) tracks[i].init(i);
    }
};
struct Studio {
    Project song;
    Output out;
    Voice held[Tracks][Keys];
    u8 keyDown[Keys], active, page;
    u16 sustain, bent;
    i16 bend;
    bool help, running, recording;
    int residue[4];
    u32 now, toastEnd;
    Text message;
    Track& track() { return song.tracks[active]; }
    void init() { clear(*this); song.init(); }
    void toast(const char* line) { message.start(line); toastEnd = now + 1300; }
    bool audible(unsigned index) const {
        const Track& t = song.tracks[index];
        if (!t.enabled || t.mute) return false;
        for (int i=0; i<Tracks; ++i) if (song.tracks[i].solo && !t.solo) return false;
        return true;
    }
    void releaseKeyboard(int k) {
        for (int i=0; i<Tracks; ++i) out.off(held[i][k]);
        keyDown[k] = 0;
    }
    void releasePedal() {
        for (int c=0; c<16; ++c) if (sustain & (1u<<c)) out.cc(c,64,0);
        sustain = 0;
    }
    void centre() {
        for (int c=0; c<16; ++c) if (bent & (1u<<c)) out.send(0xe0 | c,0,64);
        bent = 0;
        bend = 0;
    }
    void silence() {
        for (int k=0; k<Keys; ++k) releaseKeyboard(k);
        releasePedal();
        centre();
        out.panic();
    }
    void stop() { running = recording = false; silence(); }
    void leave() {
        stop();
        clear(residue);
        help = false;
    }
    void select(unsigned i, bool shift, unsigned mods) {
        Track& t = song.tracks[i];
        if (shift) { t.mute ^= 1; silence(); }
        else if (mods & 1) { t.solo ^= 1; silence(); }
        else if (mods & 4) t.arm ^= 1;
        else { active = i; centre(); }
    }
    void note(int k, int v) {
        if (v == 0) { releaseKeyboard(k); return; }
        if (keyDown[k]) return;
        keyDown[k] = 1;
        Track& t = track();
        if (!audible(active)) return;
        if (t.mode == Mono) for (int p=0; p<Keys; ++p) out.off(held[active][p]);
        const int pitch = (t.mode == Drums ? 36 : 53) + k + t.transpose + t.octave*12;
        out.on(held[active][k],t.channel,pitch,t.velocity ? t.velocity : v);
    }
    void liveTurn(int enc, int delta, bool shift, unsigned mods) {
        Track& t = track();
        if (shift) {
            switch (enc) {
            case 0: t.channel = limit(t.channel + delta,0,15); break;
            case 1: t.velocity = limit(t.velocity + delta,0,127); break;
            case 2: t.transpose = limit(t.transpose + delta,-48,48); break;
            case 3: song.bpm = limit(song.bpm + delta,30,300); break;
            }
        } else if (mods & (1u << enc)) {
            t.cc[enc] = limit(t.cc[enc] + delta,0,119);
            toast("CC ASSIGN");
        } else if ((mods & 1) && enc == 3) {
            bend = limit(bend + delta*256,-8192,8191);
            if (audible(active)) {
                out.send(0xe0 | t.channel, (bend+8192)&127, (bend+8192)>>7);
                bent |= 1u << t.channel;
            }
        } else {
            t.value[enc] = limit(t.value[enc] + delta,0,127);
            if (audible(active)) out.cc(t.channel,t.cc[enc],t.value[enc]);
        }
    }
    void event(const Event& e) {
        now = e.ms;
        int k = e.key;
        Track& t = track();
        if (e.kind == Turn) {
            if (k >= 4 || help) return;
            residue[k] += limit(e.value,-131072,131072);
            const int d = residue[k] / 1024;
            residue[k] -= d*1024;
            if (d) liveTurn(k,d,e.shift,e.mods);
            return;
        }
        int index = pitchIndex(k);
        if (e.kind == Up) {
            if (index >= 0) note(index,0);
            if (k == Mic) releasePedal();
            if (k == Press) centre();
            return;
        }
        if (k == Help) { help = !help; return; }
        if (k == Stop) { stop(); toast("PANIC"); return; }
        if (help) return;
        if (index >= 0) { note(index,e.value); return; }
        if (k>=T1 && k<=T4) { select(k-T1,e.shift,e.mods); return; }
        if (k == Mic && audible(active)) { out.cc(t.channel,64,127); sustain |= 1u<<t.channel; }
        if (k == Left || k == Right) t.octave = limit(t.octave + (k == Right ? 1 : -1),-4,4);
        if (k == Click+1) t.mode = t.mode == Drums ? Poly : t.mode+1;
    }
};
} // namespace msf
