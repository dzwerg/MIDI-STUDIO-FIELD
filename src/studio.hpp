// SPDX-License-Identifier: MIT
#pragma once
#include "routing.hpp"
#include "roll.hpp"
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
    u8 input, source;
    u8 channel, mode, velocity, gate;
    i8 transpose, octave;
    u8 mute, solo, arm, enabled;
    u8 cc[4], value[4];
    void init(int id) {
        clear(*this);
        patterns.init();
        route.init();
        enabled = 1;
        source = Together;
        channel = input = id;
        arm = id == 0;
        gate = 80;
        static const u8 defaults[] = {74,71,1,7};
        for (int i=0; i<4; ++i) { cc[i] = defaults[i]; value[i] = i == 2 ? 0 : 64; }
    }
};
struct Project {
    Track tracks[Tracks];
    u16 bpm;
    u8 recMode,bars,quant;
    u8 clockOut,transportOut,slave,transportIn,transportAuto;
    void init() {
        bpm = 120;
        recMode=Overdub; bars=4; quant=0;
        clockOut=transportOut=slave=transportIn=0; transportAuto=1;
        for (int i=0; i<Tracks; ++i) tracks[i].init(i);
    }
};
struct Studio {
    Project song;
    Output out;
    Clock clock;
    u32 random;
    Lane lanes[Tracks];
    PatternEdit edit;
    PianoRoll roll;
    Capture capture[Tracks];
    TakePlayer players[Tracks];
    u32 recordMask;
    u8 localNote[Tracks][Keys];
    RoutingState router;
    bool inputAvailable;
    Voice held[Tracks][Keys];
    u8 keyDown[Keys], active, page;
    u16 sustain, bent;
    i16 bend;
    bool help, running, recording;
    int residue[4];
    u32 now, toastEnd, confirmUntil;
    u8 confirmClear;
    Text message;
    Track& track() { return song.tracks[active]; }
    // The loader zeros the static card once. Do not clear the undo buffers again.
    void init() { song.init(); roll.init(); random=0xf17e8911u; }
    void toast(const char* line) { message.start(line); toastEnd = now + 1300; }
    bool audible(unsigned index) const {
        const Track& t = song.tracks[index];
        if (!t.enabled || t.mute) return false;
        for (int i=0; i<Tracks; ++i) if (song.tracks[i].solo && !t.solo) return false;
        return true;
    }
    void releaseKeyboard(int k) {
        for (int i=0; i<Tracks; ++i) {
            if (localNote[i][k]) record(i,0x80,localNote[i][k]-1,64);
            localNote[i][k]=0;
            out.off(held[i][k]);
        }
        keyDown[k] = 0;
    }
    void releasePedal() {
        for (int c=0; c<16; ++c) if (sustain & (1u<<c)) out.cc(c,64,0);
        for (int i=0;i<Tracks;++i) if (sustain & (1u<<song.tracks[i].channel)) record(i,0xb0,64,0);
        sustain = 0;
    }
    void centre() {
        for (int c=0; c<16; ++c) if (bent & (1u<<c)) out.send(0xe0 | c,0,64);
        for (int i=0;i<Tracks;++i) if (bent & (1u<<song.tracks[i].channel)) record(i,0xe0,0,64);
        bent = 0;
        bend = 0;
    }
    void silence() {
        for (int k=0; k<Keys; ++k) releaseKeyboard(k);
        for (int i=0;i<Tracks;++i) { lanes[i].release(out); players[i].end(out); }
        for (int i=0;i<Tracks;++i) router.thru[i].release(out);
        releasePedal();
        centre();
        out.panic();
    }
#include "transport.inc"
#include "record.inc"
#include "routing.inc"
#include "roll_controls.inc"
    void leave() {
        stop();
        clear(residue);
        router.learn=0;
        help = edit.holding = false;
    }
    void select(unsigned i, bool shift, unsigned mods) {
        router.learn=0;
        Track& t = song.tracks[i];
        if (shift) { t.mute ^= 1; silence(); }
        else if (mods & 1) { t.solo ^= 1; silence(); }
        else if (mods & 2) chooseSource(i,t.source^PatternOnly);
        else if (mods & 8) chooseSource(i,t.source^TakeOnly);
        else if (mods & 4) t.arm ^= 1;
        else {
            active=i; centre();
            edit.cursor=limit(edit.cursor,0,pattern().length-1);
            edit.tone=0;
            if (page==Editor) roll.open(t.take);
        }
    }
    void note(int k, int v) {
        if (v == 0) { releaseKeyboard(k); return; }
        if (keyDown[k]) return;
        keyDown[k] = 1;
        for (int i=0;i<Tracks;++i) {
            Track& t=song.tracks[i];
            if (!t.route.plays(k,i==active) || !audible(i)) continue;
            if (t.mode == Mono) for (int p=0; p<Keys; ++p) if (localNote[i][p]) {
                record(i,0x80,localNote[i][p]-1,64);
                localNote[i][p]=0;
                out.off(held[i][p]);
            }
            const int base = (t.mode == Drums ? 36 : 53) + k + t.octave*12;
            const int pitch = base + t.transpose;
            if (base<0 || base>127 || pitch<0 || pitch>127) continue;
            int velocity=t.velocity ? t.velocity : v;
            localNote[i][k]=base+1;
            record(i,0x90,base,velocity);
            out.on(held[i][k],t.channel,pitch,velocity);
        }
    }
    void liveTurn(int enc, int delta, bool shift, unsigned mods) {
        Track& t = track();
        if (shift) {
            switch (enc) {
            case 0: routeChannel(t.channel+delta); break;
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
                record(active,0xe0,(bend+8192)&127,(bend+8192)>>7);
                bent |= 1u << t.channel;
            }
        } else {
            t.value[enc] = limit(t.value[enc] + delta,0,127);
            if (audible(active)) {
                out.cc(t.channel,t.cc[enc],t.value[enc]);
                record(active,0xb0,t.cc[enc],t.value[enc]);
            }
        }
    }
    void event(const Event& e) {
        tickTo(e.ms);
        if (e.kind==Midi) { incoming(e.key,e.value&255,(e.value>>8)&255); return; }
        int k = e.key;
        Track& t = track();
        if (e.kind == Turn) {
            if (k >= 4 || help) return;
            residue[k] += limit(e.value,-131072,131072);
            const int d = residue[k] / 1024;
            residue[k] -= d*1024;
            if (!d) return;
            if (page==Sequencer) seqTurn(k,d,e.shift,e.mods);
            else if (page==Recorder) recTurn(k,d);
            else if (page==Routing) routeTurn(k,d);
            else if (page==Editor) turnRoll(k,d,e.shift,e.mods);
            else if (page==Settings) {
                if (e.shift) song.bpm=limit(song.bpm+d,30,300);
                else if (d>0 && (k==0 || k==2) && !inputAvailable) toast("NO USB RX");
                else clockOption(k,d>0);
            } else liveTurn(k,d,e.shift,e.mods);
            return;
        }
        int index = pitchIndex(k);
        if (e.kind == Up) {
            if (k==Seq) edit.holding=false;
            if (index >= 0) { bool was=keyDown[index]; note(index,0); if (was) advanceStep(); }
            if (k == Mic) releasePedal();
            if (k == Press) centre();
            return;
        }
        if (k!=Cut) confirmClear=0;
        if (k == Help) { help = !help; return; }
        if (k == Stop) { stop(); toast("PANIC"); return; }
        if (help) return;
        if (k==Rec) { recordButton(e.shift); return; }
        if (k==Play) { if (!recording) start(e.shift); return; }
        if (k==Seq) { enter(Sequencer); edit.holding=true; return; }
        if (k==Tempo) { enter(Settings); return; }
        int sound=soundIndex(k);
        if (sound>=0 && edit.holding && page==Sequencer) {
            edit.cursor=limit((edit.cursor&~7)+sound,0,pattern().length-1);
            edit.tone=0; return;
        }
        if ((sound>=0 && sound<=Editor) || sound==Routing) { enter(sound); return; }
        if (e.shift && (k==Lift || k==Drop)) {
            if (page==Editor || page==Recorder) restoreRoll(k==Drop);
            else restore(k==Drop);
            return;
        }
        if (k==Cut && ((page==Sequencer && edit.holding) || page==Recorder)) {
            eraseCurrent(page==Recorder); return;
        }
        if (index >= 0) {
            if (page==Editor && !keyDown[index]) {
                if (roll.automation) { toast("CLICK RED TO INSERT CC"); return; }
                addRoll((t.mode==Drums?36:53)+index+t.octave*12,t.velocity?t.velocity:e.value);
            }
            if (page==Sequencer && (!edit.through || edit.holding) && !keyDown[index])
                seqNote(index,e.value);
            note(index,e.value);
            return;
        }
        if (k>=T1 && k<=T4) { select(k-T1,e.shift,e.mods); return; }
        if (k==Mic) for (int i=0;i<Tracks;++i) {
            Track& dest=song.tracks[i];
            if (!audible(i) || !dest.route.local || (i!=active && !dest.route.layer)) continue;
            if (!(sustain&(1u<<dest.channel))) out.cc(dest.channel,64,127);
            record(i,0xb0,64,127);
            sustain|=1u<<dest.channel;
        }
        if (page==Editor) { rollAction(k,e.shift); return; }
        if (k == Left || k == Right) t.octave = limit(t.octave + (k == Right ? 1 : -1),-4,4);
        if (page==Routing) { routeAction(k); return; }
        if (page==Sequencer) { seqAction(k,e.shift); return; }
        if (page==Recorder) {
            if (k==Click+3 && !recording) t.arm^=1;
            return;
        }
        if (page==Settings) {
            if (k>=Click && k<Click+4) {
                int n=k-Click;
                if (e.shift && n==3) { followClock(); return; }
                bool value=n==0?song.slave:n==1?song.clockOut:n==2?song.transportIn:song.transportOut;
                if (!value && (n==0 || n==2) && !inputAvailable) toast("NO USB RX");
                else clockOption(n,!value);
            }
            return;
        }
        if (k == Click+1) t.mode = t.mode == Drums ? Poly : t.mode+1;
    }
};
} // namespace msf
