    void finishPulse(int i,u32 tick=~0u) {
        Performance& p=performance[i];
        if (!p.sounding) return;
        out.off(p.pulse);
        record(i,0x80,p.note,64,tick);
        p.sounding=false;
    }
    void endRoot(int i,Root& root,u8 release=64) {
        Performance& perf=performance[i];
        for (int j=0;j<root.count;++j) {
            if (root.arp) perf.remove(root.notes[j],song.tracks[i].arp.hold);
            else {
                out.off(root.voices[j],release);
                record(i,0x80,root.notes[j],release);
            }
        }
        root.count=0;
        if (!perf.size) { finishPulse(i); perf.started=false; }
    }
    void resetGenerators(int i) {
        Performance& perf=performance[i];
        for (int k=0;k<Keys;++k) if (perf.keys[k].count) endRoot(i,perf.keys[k]);
        for (InputRoot& r:perf.external) if (r.depth) {
            endRoot(i,r.root);
            r.depth=0;
        }
        finishPulse(i);
        perf.empty();
    }
    void beginRoot(int i,Root& root,int base,u8 velocity) {
        Track& t=song.tracks[i];
        Performance& perf=performance[i];
        if (root.count) endRoot(i,root);
        if (arpeggiates(i) && !perf.held && perf.size) {
            finishPulse(i);
            perf.empty();
        }
        if (!arpeggiates(i) && !harmonizes(i) && t.mode==Mono) {
            for (Root& other:perf.keys) if (other.count) endRoot(i,other);
            for (InputRoot& r:perf.external) if (r.depth && &r.root!=&root) {
                endRoot(i,r.root); r.depth=0;
            }
        }
        root.arp=arpeggiates(i);
        u8 pitches[Voices];
        const int n=t.chord.expand(pitches,base,harmonizes(i));
        if (harmonizes(i) && t.chord.current().velocity) velocity=t.chord.current().velocity;
        for (int j=0;j<n;++j) {
            int pitch=pitches[j]+t.transpose;
            if (pitch<0 || pitch>127) continue;
            const int v=root.count++;
            root.notes[v]=pitches[j];
            if (root.arp) perf.add(pitches[j],velocity);
            else {
                record(i,0x90,pitches[j],velocity);
                out.on(root.voices[v],t.address(),pitch,velocity);
                if (t.mode==Mono && !harmonizes(i)) break;
            }
        }
    }
    void incomingRoot(unsigned i,u8 src,u8 type,u8 note,u8 velocity) {
        Performance& perf=performance[i];
        InputRoot* free=0;
        for (InputRoot& r:perf.external) {
            if (!r.depth) { if (!free) free=&r; continue; }
            if (r.source==src && r.note==note) {
                if (type==0x80) {
                    if (!--r.depth) endRoot(i,r.root,velocity);
                } else if (r.depth<255) ++r.depth;
                return;
            }
        }
        if (type==0x80) return;
        if (!free) { toast("64 ROOTS / TRACK"); return; }
        free->depth=1; free->source=src; free->note=note;
        const Track& t=song.tracks[i];
        beginRoot(i,free->root,note,t.velocity?t.velocity:velocity);
    }
    void generators(u32 at) {
        for (int i=0;i<Tracks;++i) {
            Track& t=song.tracks[i];
            Performance& p=performance[i];
            if (!arpeggiates(i) || !p.size || !audible(i)) {
                if (p.sounding) finishPulse(i);
                p.started=false;
                continue;
            }
            const ArpConfig& a=t.arp;
            if (p.dirty) p.build(a);
            if (!p.started) { p.phase=0; p.next=at; p.started=true; }
            for (int work=0;work<48 && due(at,p.next);++work) {
                if (p.sounding) finishPulse(i,p.end);
                int pitch=p.nextPitch(a,arpRandom);
                const u32 width=unit(a.rate), swing=(width*a.swing)/100;
                u32 span=(p.phase&1)?width-swing:width+swing;
                u32 gate=(span*a.gate)/100;
                p.end=p.next+(gate?gate:1);
                if (pitch>=0 && pitch+t.transpose>=0 && pitch+t.transpose<=127) {
                    p.note=pitch; p.sounding=true;
                    out.on(p.pulse,t.address(),pitch+t.transpose,p.velocity[pitch]);
                    record(i,0x90,pitch,p.velocity[pitch],p.next);
                }
                ++p.phase;
                p.next+=span;
            }
            if (p.sounding && due(at,p.end)) finishPulse(i,p.end);
        }
    }
    void arpTurn(int k,int d,bool shift) {
        ArpConfig& a=track().arp;
        if (shift) {
            if (k==0) a.swing=limit(a.swing+d,0,50);
            if (k==1) song.bpm=limit(song.bpm+d,30,300);
            if (k==2) track().transpose=limit(track().transpose+d,-48,48);
            if (k==3) track().velocity=limit(track().velocity+d,0,127);
        } else {
            if (k==0) a.order=limit(a.order+d,0,Played);
            if (k==1) a.rate=limit(a.rate+d,0,Rates-1);
            if (k==2) a.octaves=limit(a.octaves+d,1,4);
            if (k==3) a.gate=limit(a.gate+d,1,100);
        }
        performance[active].dirty=true;
    }
    void arpAction(int k) {
        ArpConfig& a=track().arp;
        if (k==Click && mode==Concert) {
            resetGenerators(active);
            router.thru[active].release(out);
            a.enabled^=1;
        }
        if (k==Click+1) {
            finishPulse(active); performance[active].started=false;
        }
        if (k==Click+2) {
            performance[active].dirty=true;
            a.order=(a.order+1)%(Played+1);
        }
        if (k==Click+3) {
            a.hold^=1;
            if (!a.hold) {
                Performance& p=performance[active];
                for (int n=0;n<128;++n) if (p.originalVelocity[n] && !p.owners[n]) {
                    ++p.owners[n]; ++p.held; p.remove(n,false);
                }
                if (!p.size) { finishPulse(active); p.started=false; }
            }
        }
    }
    void toggleChord() {
        // The arpeggiator owns its running pulse and held keys. Chord
        // changes affect its next input without clearing that performance.
        if (!track().arp.enabled) {
            for (InputRoot& r:performance[active].external) if (r.depth) {
                endRoot(active,r.root);
                r.depth=0;
            }
            router.thru[active].release(out);
        }
        track().chord.enabled^=1;
    }
    void learnTone(int k) {
        int base=(track().mode==Drums?36:53)+k+track().octave*12;
        if (base<0 || base>127) { toast("OUT OF RANGE"); return; }
        if (!chords.draft.count) { chords.draft.init(); chords.draft.reference=base; }
        else if (!chords.draft.append(base-chords.draft.reference)) toast("DUPLICATE / LIMIT");
    }
    void chordTurn(int k,int d) {
        if (chords.learning) return;
        ChordConfig& chord=track().chord;
        Shape& shape=chord.current();
        if (k==0) {
            chord.selected=limit(chord.selected+d,0,Banks-1);
            chords.index=0;
        }
        if (k==1) chords.index=limit(chords.index+d,0,shape.count-1);
        if (k==2 && chords.index && chords.index<shape.count) {
            int pitch=limit(shape.offset[chords.index]+d,-48,48);
            if (shape.contains(pitch)) toast("NOTE ALREADY PRESENT");
            else shape.offset[chords.index]=pitch;
        }
        if (k==3) track().transpose=limit(track().transpose+d,-48,48);
        if (k==2 && !chords.index) toast("ROOT IS FIXED");
    }
    void chordAction(int k) {
        ChordConfig& chord=track().chord;
        Shape& shape=chord.current();
        if (k==Click+3) {
            if (!chords.learning) {
                chords.draft.count=0;
                chords.learning=true;
            } else {
                if (!chords.draft.count) { toast("PLAY THE ROOT FIRST"); return; }
                shape=chords.draft;
                toast("CHORD STORED");
                chords.learning=false; chords.index=0;
            }
            return;
        }
        if (chords.learning) { if (k==Cut) chords.learning=false; return; }
        if (k==Click+1) {
            if (!chords.index) { toast("ROOT IS FIXED"); return; }
            shape.erase(chords.index); chords.index=0;
        }
        if (k==Click+2) {
            int next=1;
            while (next<48 && shape.contains(next)) ++next;
            if (shape.append(next)) chords.index=shape.count-1;
            else toast("CHORD FULL");
        }
        if (k==Lift) { chords.clip=shape; toast("CHORD COPIED"); }
        if (k==Drop) {
            if (!chords.clip.count) { toast("COPY A SHAPE FIRST"); return; }
            if (shape.count>1 && !confirmEdit(PasteShape,"DROP AGAIN / REPLACE SHAPE")) return;
            shape=chords.clip; chords.index=0; toast("SHAPE PASTED");
        }
        if (k==Cut) {
            if (shape.count>1 && !confirmEdit(ResetShape,"CUT AGAIN / RESET SHAPE")) return;
            shape.init(); chords.index=0; toast("SHAPE RESET");
        }
    }
