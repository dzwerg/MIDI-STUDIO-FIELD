// SPDX-License-Identifier: MIT
#pragma once
#include "midi_files.hpp"
#include "roll.hpp"
namespace msf {
struct Studio {
    Project song;
    SavedState saved;
    bool dirty() const { return saved.changed(song); }
    u8 mode,returnPage,steps[Tracks];
    bool setup;
    u8 section,replaceMask;
    u32 replaceUntil;
    bool replacing() const { return replaceMask && !due(now,replaceUntil); }
    FileDesk files;
    MidiDesk midiFiles;
    Output out;
    Clock clock;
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
    u32 arpRandom;
    RoutingState router;
    bool inputAvailable,osAvailable;
    u8 keyDown[Keys], active, page;
    u32 localPedals[Tracks], manualPedals[Tracks];
    u8 bent,bendTrack;
    i16 bend;
    bool help, running, recording, hasPosition;
    int residue[4];
    u32 now, toastEnd, confirmUntil;
    enum EditWarning { OverwritePattern=64, DuplicatePattern, PasteShape, ResetShape };
    u8 confirmClear;
    Text message;
    Track& track() { return song.tracks[active]; }
    // The loader zeros the static card once. Do not clear the undo buffers again.
    void init() { song.init(); saved.remember(song); out.sync=song.sync; roll.init(); files.init(song); midiFiles.init(); random=0xf17e8911u; arpRandom=0x6abdd232u; }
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
        for (int i=0;i<Tracks;++i) silenceTrack(i);
        clear(keyDown);
        centre();
        if (panic || out.failed()) out.panic();
    }
#include "transport.inc"
#include "record.inc"
#include "routing.inc"
#include "roll_controls.inc"
#include "projects.inc"
#include "midi_files.inc"
#include "harmony.inc"
    void leave() {
        stop(false,true);
        clear(residue);
        router.learn=0;
        help = edit.holding = chords.learning = false;
        files.confirm=midiFiles.confirm=false; confirmClear=replaceMask=0;
    }
    void select(unsigned i) {
        if (active==i) return;
        router.learn=0;
        chords.learning=false; chords.index=0;
        replaceMask=confirmClear=0;
        files.confirm=midiFiles.confirm=false;
        if ((mode==Sequencer || mode==Recorder) && running && !recording) stop();
        if (mode==Arp || mode==Chord) {
            // Held generators belong to the previous focus, including HOLD.
            silence(false);
            out.cancel(Together,-1,true);
        }
        centre();
        steps[active]=edit.cursor;
        active=i;
        edit.cursor=limit(steps[i],0,pattern().length-1);
        edit.tone=0;
        if (page==Editor) roll.open(track().take);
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
                out.message(0xe0,t.address(), (bend+8192)&127, (bend+8192)>>7);
                record(active,0xe0,(bend+8192)&127,(bend+8192)>>7);
                bent=t.address()+1; bendTrack=active;
            }
        } else {
            t.value[enc] = limit(t.value[enc] + delta,0,127);
            if (audible(active)) {
                if (t.cc[enc]==64) out.pedal(manualPedals[active],t.address(),t.value[enc]);
                else out.cc(t.address(),t.cc[enc],t.value[enc]);
                record(active,0xb0,t.cc[enc],t.value[enc]);
            }
        }
    }
#include "navigation.inc"
    void event(const Event& e) {
        tickTo(e.ms);
        if (e.kind==Midi) { incoming(e.key,e.value&255,(e.value>>8)&255,e.mods); return; }
        int k = e.key;
        Track& t = track();
        if (e.kind == Turn) {
            replaceMask=confirmClear=0;
            if (k >= 4 || help) return;
            residue[k] += limit(e.value,-131072,131072);
            const int d = residue[k] / 1024;
            residue[k] -= d*1024;
            if (!d) return;
            if (setup) setupTurn(k,d);
            else if (page==TrackList || page==Concert) trackTurn(k,d);
            else if (page==Sequencer) seqTurn(k,d,e.shift,e.mods?1u<<k:0);
            else if (page==Recorder) recorderTurn(k,d);
            else if (page==Routing) routeTurn(k,d);
            else if (page==Editor) turnRoll(k,d,e.shift,e.mods);
            else if (page==Projects && midiFiles.visible) midiFiles.turn(k,d);
            else if (page==Projects) projectTurn(k,d);
            else if (page==Arp) arpTurn(k,d,e.shift);
            else if (page==Chord) chordTurn(k,d);
            else if (page==Settings) {
                if (e.shift) song.bpm=limit(song.bpm+d,30,300);
                else if (d>0 && (k==0 || k==2) && !inputAvailable) toast("NO USB RX");
                else clockOption(k,d>0);
            } else liveTurn(k,d,e.shift,e.mods);
            return;
        }
        int index = pitchIndex(k);
        if (e.kind == Up) {
            if (soundIndex(k)==Sequencer) edit.holding=false;
            if (index >= 0) { bool was=keyDown[index]; note(index,0); if (was) advanceStep(); }
            if (k == Mic) releasePedal();
            if (k == Press) centre();
            return;
        }
        if (k!=Rec && !(k>=Press && k<Press+4) && replacing()) {
            replaceMask=0;
            message.n=0;
            if (k==Drum) { toast("CANCELLED"); return; }
        }
        if (confirmClear && due(now,confirmUntil)) confirmClear=0;
        if (k==Drum && (files.confirm || midiFiles.confirm || confirmClear)) {
            files.confirm=midiFiles.confirm=false; confirmClear=0; toast("CANCELLED"); return;
        }
        if (k!=Cut && k!=Drop) confirmClear=0;
        if (page==Projects && k!=Click+3 && (k<Press || k>=Press+4)) files.confirm=midiFiles.confirm=false;
        if (k==Help) { help=!help; message.n=0; return; }
        if (k==Drum) { back(); return; }
        if (k==Stop) {
            stop(false,e.shift);
            toast(e.shift?"PANIC":"STOPPED");
            return;
        }
        if (k>=T1 && k<=T4) { select(k-T1); return; }
        if (k==Seq || k==Tape) return;
        if (k==Play || k==Rec) help=false;
        if (help && soundIndex(k)<0 && k!=Mixer && k!=Tempo) return;
        if (k==Synth) { openSetup(); return; }
        if (k==Mixer) { enter(page==TrackList?int(returnPage):int(TrackList)); return; }
        if (k==Rec) { recordButton(e.shift); return; }
        if (k==Play) {
            if (!recording && (mode==Recorder || mode==Sequencer || mode==Concert ||
                song.clockOut || song.transportOut)) start(e.shift);
            return;
        }
        if (k==Tempo) { enter(page==Settings?int(returnPage):int(Settings)); return; }
        int sound=soundIndex(k);
        if (sound>=0 && edit.holding && page==Sequencer) {
            edit.cursor=limit((edit.cursor&~7)+sound,0,pattern().length-1);
            edit.tone=0; return;
        }
        if (sound==Editor && e.shift) { enter(page==Routing?int(mode):int(Routing)); return; }
        if (sound==Editor && mode!=Recorder) {
            if (page!=mode) enter(mode);
            openSetup();
            return;
        }
        if (sound==Editor && page==Editor) { enter(mode); return; }
        if (sound>=0 && sound<=Projects) {
            enter(sound);
            edit.holding=sound==Sequencer;
            return;
        }
        if (setup && setupAction(k,e.shift)) return;
        if ((page==TrackList || page==Concert) && k>=Click && k<Click+4) { trackClick(k-Click); return; }
        if (page==Projects && (k==Lift || k==Drop) && !e.shift) { toggleMidiFiles(); return; }
        if (page==Projects && k>=Click && k<Click+4) {
            if (midiFiles.visible) fileAction(k);
            else projectAction(k);
            return;
        }
        if (e.shift && (k==Lift || k==Drop)) {
            if (page==Editor || page==Recorder) restoreRoll(k==Drop);
            else if (page==Sequencer) restore(k==Drop);
            return;
        }
        if (!setup && k==Cut && ((page==Sequencer && edit.holding) || page==Recorder)) {
            eraseCurrent(page==Recorder); return;
        }
        if (index >= 0) {
            if (page==Chord && chords.learning) { learnTone(index); return; }
            if (page==Editor && !setup && !keyDown[index]) {
                if (roll.automation) { toast("CLICK RED TO INSERT CC"); return; }
                addRoll((t.mode==Drums?36:53)+index+t.octave*12,t.velocity?t.velocity:e.value);
            }
            if (page==Sequencer && !setup && (!edit.through || edit.holding) && !keyDown[index])
                seqNote(index,e.value);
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
        if (page==Editor) { rollAction(k,e.shift); return; }
        if (k==Left || k==Right) {
            t.octave=limit(t.octave+(k==Right ? 1 : -1),-4,4);
            Text value;
            toast(value.start("OCTAVE ").num(t.octave).data);
            return;
        }
        if (page==Arp) { arpAction(k); return; }
        if (page==Chord) { chordAction(k); return; }
        if (page==Routing) { routeAction(k); return; }
        if (page==Sequencer) { if (!setup) seqAction(k,e.shift); return; }
        if (page==Recorder) {
            if (k>=Click && k<Click+4) recorderClick(k-Click);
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
