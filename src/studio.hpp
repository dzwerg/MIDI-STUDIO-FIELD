// SPDX-License-Identifier: MIT
#pragma once
#include "midi_files.hpp"
#include "roll.hpp"
#include "dj.hpp"
namespace msf {
struct Studio {
    Project song;
    SavedState saved;
    bool dirty() const { return saved.changed(song); }
    u8 mode,returnPage,steps[Tracks],menuAction;
    u32 takeTime[Tracks];
    u8 takeZoom[Tracks],takeGrid[Tracks];
    bool contextFiles,returnTools;
    u8 returnSection,returnIndex;
    bool setup;
    u8 section,replaceMask;
    bool replacing() const { return replaceMask!=0; }
    FileDesk files;
    Output out;
    Clock clock;
    ManualKeys dj;
    u32 random;
    Lane lanes[Tracks];
    PatternEdit edit;
    PianoRoll roll;
    Capture capture[Tracks];
    TakePlayer players[Tracks];
    u32 recordMask;
    bool stepRecording;
    Performance performance[Tracks];
    ChordEdit chords;
    Clock preview;
    Voice auditionVoice;
    u32 auditionUntil;
    u32 arpRandom;
    RoutingState router;
    bool inputAvailable,osAvailable;
    u8 keyDown[Keys], active, page;
    u32 localPedals[Tracks], manualPedals[Tracks];
    u8 bent,bendTrack;
    i16 bend;
    bool help, running, recording, hasPosition;
    int residue[4];
    u32 now, toastEnd;
    enum EditWarning { OverwritePattern=64, DuplicatePattern, PasteShape, ResetShape };
    u8 confirmClear;
    Text message;
    Track& track() { return song.tracks[active]; }
    // The loader zeros the static card once. Do not clear the undo buffers again.
    void init() { song.init(); saved.remember(song); out.sync=song.sync; roll.init(); files.init(); for (u8& z:takeZoom) z=2; for (u8& g:takeGrid) g=4; random=0xf17e8911u; arpRandom=0x6abdd232u; }
    void toast(const char* line) { message.start(line); toastEnd = now + 1300; }
    u32 audibleMask() const {
        u32 enabled=0,solo=0;
        for (int i=0;i<Tracks;++i) {
            const Track& t=song.tracks[i];
            if (t.enabled && !t.mute) enabled|=1u<<i;
            if (t.solo) solo|=1u<<i;
        }
        return solo ? (enabled&solo) : enabled;
    }
    bool audible(unsigned index) const { return (audibleMask()&(1u<<index))!=0; }
    void releaseKeyboard(int k) {
        for (int i=0;i<Tracks;++i) {
            Root& root=performance[i].keys[k];
            if (root.count) endRoot(i,root);
        }
        keyDown[k] = 0;
    }
    void liftLocal(int i) {
        if (localPedals[i]) {
            out.lift(localPedals[i]);
            record(i,0xb0,64,0);
        }
    }
    void releasePedal() {
        for (int i=0;i<Tracks;++i) liftLocal(i);
    }
    void centre() {
        if (bent) {
            out.message(0xe0,bent-1,0,64);
            record(bendTrack,0xe0,0,64);
        }
        bent=0;
        bend=0;
    }
    void releasePlayback(int i,u8 sources) {
        if (sources&PatternOnly) { out.origin(PatternOnly,i); lanes[i].release(out); }
        if (sources&TakeOnly) { out.origin(TakeOnly,i); players[i].end(out); }
        out.origin(NoSource);
    }
    void silenceTrack(int i) {
        if (i==active && dj.down) dj.releaseAll(out);
        releasePlayback(i,Together);
        router.thru[i].release(out);
        resetGenerators(i);
        releaseControls(i);
    }
    void releaseControls(int i) {
        liftLocal(i);
        if (manualPedals[i]) {
            out.lift(manualPedals[i]);
            record(i,0xb0,64,0);
        }
        if (bent && bendTrack==i) centre();
    }
    void updateAudible(u32 before) {
        const u32 lost=before & ~audibleMask();
        for (int i=0;i<Tracks;++i) if (lost & (1u<<i)) {
            silenceTrack(i);
            out.cancel(Together,i);
        }
    }
    void silence(bool panic=true) {
        out.off(auditionVoice);
        for (int i=0;i<Tracks;++i) silenceTrack(i);
        clear(keyDown);
        centre();
        if (panic || out.failed()) out.panic();
    }
#include "dj.inc"
#include "transport.inc"
#include "record.inc"
#include "routing.inc"
#include "pattern_roll.inc"
#include "roll_controls.inc"
#include "projects.inc"
#include "midi_files.inc"
#include "harmony.inc"
    void leave() {
        stop(false,true);
        clear(residue);
        router.learn=0;
        help = chords.learning = false;
        files.confirm=false; files.refresh=true; confirmClear=replaceMask=0;
    }
    void select(unsigned i) {
        if (active==i) return;
        out.off(auditionVoice);
        router.learn=0;
        chords.learning=false; chords.index=0;
        replaceMask=confirmClear=0;
        files.confirm=false;
        if (running && recording && stepRecording) {
            // Moving step entry to another track cannot start that pattern.
            stop();
            recording=stepRecording=true;
        } else if (dj.paused || (musicalRoll() && running && !recording)) stop();
        if (mode==Arp || mode==Chord) {
            // Held generators belong to the previous focus, including HOLD.
            silence(false);
            out.cancel(Together,-1,true);
        }
        centre();
        steps[active]=edit.cursor;
        active=i;
        if (recording && stepRecording) recordMask=1u<<i;
        if (page==Projects) files.changeTrack(active,song);
        roll.time=takeTime[i]; roll.zoom=takeZoom[i]; roll.grid=takeGrid[i];
        edit.cursor=limit(steps[i],0,pattern().length-1);
        edit.tone=0;
        if ((page==Editor || returnPage==Editor) && musicalRoll()) openRoll();
        clear(residue);
    }
    void note(int k, int v) {
        if (v == 0) { releaseKeyboard(k); return; }
        if (keyDown[k]) return;
        keyDown[k] = 1;
        for (int i=0;i<Tracks;++i) {
            Track& t=song.tracks[i];
            if (!t.route.plays(k,i==active) || !audible(i)) continue;
            int base=(t.mode==Drums?36:53)+k+t.octave*12;
            if (base<0 || base>127) continue;
            beginRoot(i,performance[i].keys[k],base,t.velocity?t.velocity:v);
        }
    }
    void liveTurn(int enc,int delta) {
        Track& t=track();
        t.value[enc]=limit(t.value[enc]+delta,0,127);
        if (!audible(active)) return;
        if (t.cc[enc]==64) out.pedal(manualPedals[active],t.address(),t.value[enc]);
        else out.cc(t.address(),t.cc[enc],t.value[enc]);
        record(active,0xb0,t.cc[enc],t.value[enc]);
    }
    void bendTurn(int d) {
        bend=limit(bend+d*256,-8192,8191);
        if (!audible(active)) return;
        out.message(0xe0,track().address(),(bend+8192)&127,(bend+8192)>>7);
        record(active,0xe0,(bend+8192)&127,(bend+8192)>>7);
        bent=track().address()+1; bendTrack=active;
    }
#include "navigation.inc"
    void event(const Event& e) {
        tickTo(e.ms);
        if (e.kind==Midi) { incoming(e.key,e.value&255,(e.value>>8)&255,e.mods); return; }
        int k = e.key;
        Track& t = track();
        if (e.kind==Turn) {
            if (k>=4 || e.mods || help) return;
            residue[k]+=limit(e.value,-131072,131072);
            const int d=residue[k]/1024;
            residue[k]-=d*1024;
            if (!d) return;
            cancelConfirm();
            turnControl(k,d,e.shift);
            return;
        }
        const int index=pitchIndex(k);
        if (e.kind==Up) {
            if (index>=0 && dj.paused) { djUp(index); return; }
            if (index>=0) { bool was=keyDown[index]; note(index,0); if (was) advanceStep(); }
            if (k==Mic) releasePedal();
            if (k==Shift) centre();
            return;
        }
        if (k>=Press && k<Press+4) return;
        if (k==Stop) {
            cancelConfirm();
            stop(false,e.shift);
            toast(e.shift?"PANIC":"STOPPED");
            return;
        }
        if (k!=Rec) replaceMask=0;
        if ((k!=Click+3 && confirmClear!=ResetShape && confirmClear!=PasteShape) ||
            (confirmClear==ResetShape && k!=Click) || (confirmClear==PasteShape && k!=Drop)) confirmClear=0;
        if (k!=Click+3) files.confirm=false;
        if (k>=T1 && k<=T4) { select(k-T1); return; }
        if (k==Help) { help=!help; cancelConfirm(); message.n=0; return; }
        if (k==Seq || k==Tape || k==Synth || k==Drum) return;
        if (k==Mixer || k==Tempo) { overlay(k==Mixer?TrackList:Settings); return; }
        if (k==Rec || k==Play) {
            help=false;
            if (k==Rec) {
                if (dj.paused) stop();
                recordButton(e.shift);
            }
            else if (dj.paused) start(true);
            else if (!e.shift && running && !recording && musicalRoll()) pauseDJ();
            else if (!recording && (mode==Recorder || mode==Sequencer || mode==Concert ||
                     song.clockOut || song.transportOut)) start(e.shift);
            return;
        }
        const int sound=soundIndex(k);
        if (sound>=0) { soundButton(sound,e.shift); return; }
        if (dj.paused && index>=0) { djDown(index); return; }
        if (dj.paused && k==Mic) return;
        if (help) return;
        if (index>=0) {
            if (page==Editor && mode==Chord && chords.learning) { learnTone(index); return; }
            if (page==Editor && musicalRoll() && !setup && !keyDown[index]) {
                if (roll.automation) { toast("CLICK RED TO INSERT CC"); return; }
                addRoll((t.mode==Drums?36:53)+index+t.octave*12,t.velocity?t.velocity:e.value);
            }
            if (page==Sequencer && !edit.through && !keyDown[index]) seqNote(index,e.value);
            note(index,e.value);
            return;
        }
        if (k==Mic) for (int i=0;i<Tracks;++i) {
            Track& dest=song.tracks[i];
            if (!audible(i) || !dest.route.local || (i!=active && !dest.route.layer)) continue;
            if (localPedals[i]) continue;
            out.pedal(localPedals[i],dest.address(),127);
            record(i,0xb0,64,127);
        }
        if (k==Left || k==Right) {
            arrow(k==Right?1:-1,e.shift);
            return;
        }
        buttonControl(k,e.shift);
    }
};
} // namespace msf
