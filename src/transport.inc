// Member functions of Studio. All state changes run on the frame thread.
    Pattern& pattern() { return track().patterns.current(); }
    Step& step() { return pattern().steps[edit.cursor]; }
    // Only the musical mode owns sources. Opening a menu cannot arm a lane.
    unsigned sources(unsigned i) const {
        if (mode==Concert) return song.tracks[i].source;
        if (mode==Recorder && recording) return armed(i) ? TakeOnly : NoSource;
        if (i!=active) return NoSource;
        return mode==Sequencer?PatternOnly:mode==Recorder?TakeOnly:NoSource;
    }
    bool arpeggiates(unsigned i) const {
        return mode==Concert ? song.tracks[i].arp.enabled!=0 : mode==Arp && i==active;
    }
    bool harmonizes(unsigned i) const {
        return mode==Concert ? song.tracks[i].chord.enabled!=0 : mode==Chord && i==active;
    }
    void cancelConfirm() {
        files.confirm=false;
        replaceMask=confirmClear=0;
    }
    void enter(int target) {
        const bool main=target<=Concert && target!=Editor;
        if (dj.paused && !main && target!=Editor) stop();
        if (main && mode!=target) {
            stop(); centre();
            hasPosition=false;
            mode=target;
        }
        if (target==Editor && recording && (mode==Recorder || mode==Sequencer)) {
            toast("FINISH REC FIRST"); return;
        }
        if (target==Projects) files.open(contextFiles?contextKind(mode):StudioFile,active,song);
        if (target==Routing) router.tab=(mode==Sequencer || mode==Recorder)?4:int(Channels);
        if (target==Editor && musicalRoll() && page!=Editor) openRoll();
        if (main) {
            returnPage=mode;
            roll.time=takeTime[active]; roll.zoom=takeZoom[active]; roll.grid=takeGrid[active];
        }
        cancelConfirm();
        out.off(auditionVoice);
        setup=false; section=menuAction=0;
        chords.learning=false; chords.index=0;
        help=false; page=target;
        router.learn=0;
        clear(residue);
        edit.cursor=limit(edit.cursor,0,pattern().length-1);
        if (edit.tone>=step().count) edit.tone=0;
        message.n=0;
    }
    void rememberView() {
        if (page!=Editor && page!=mode) return;
        returnPage=page;
        returnTools=setup;
        returnSection=section;
        returnIndex=chords.index;
    }
    void overlay(int target) {
        if (page==target) {
            if (returnPage==Editor && !recording) {
                cancelConfirm(); page=Editor; setup=returnTools; help=false;
                chords.index=limit(returnIndex,0,track().chord.current().count-1);
                section=returnSection; message.n=0; clear(residue); router.learn=0;
            } else enter(mode);
            return;
        }
        rememberView();
        enter(target);
    }
    void chooseSource(int i,int next) {
        Track& t=song.tracks[i];
        const u8 removed=t.source&~next;
        if (mode==Concert && removed) {
            releasePlayback(i,removed);
            out.cancel(removed,i);
        }
        t.source=next;
        Text title;
        toast(title.start("T").num(i+1).add(" / ").add(sourceName(next)).data);
    }
    bool confirmEdit(u8 token,const char* prompt) {
        if (confirmClear==token) {
            confirmClear=0;
            return true;
        }
        confirmClear=token;
        toast(prompt);
        return false;
    }
    bool populated(const Pattern& p) const {
        if (p.length!=16 || p.rate!=4 || p.swing || !p.loop || p.in || p.out) return true;
        for (const Step& st:p.steps)
            if (st.count || st.tie || st.ccOn || st.gate || st.micro ||
                st.repeat!=1 || st.chance!=100) return true;
        return false;
    }
    void eraseCurrent(bool take) {
        if (dj.paused) stop();
        if (recording) { toast("FINISH REC FIRST"); return; }
        const u8 token=1+active*(Banks+1)+(take?int(Banks):int(track().patterns.selected));
        if (!confirmEdit(token,take?"RED AGAIN / CLEAR TAKE":"RED AGAIN / CLEAR PATTERN")) return;
        if (take) {
            players[active].end(out);
            roll.log.save(track().take,active,now);
            track().take.reset(); players[active].rewind(track().take); saved.music=true;
            if (mode==Recorder && returnPage==Editor) roll.open(track().take);
            toast("TAKE CLEARED");
        } else {
            snapshot();
            lanes[active].release(out);
            pattern().init();
            edit.cursor=edit.tone=0;
            toast("PATTERN CLEARED");
        }
    }
    void playTo(u32 position) {
        const u32 mask=audibleMask();
        for (int i=0;i<Tracks;++i) {
            out.origin(PatternOnly,i);
            lanes[i].advance(out,song.tracks[i],(mask&(1u<<i)) && (sources(i)&PatternOnly),position,random);
        }
        for (int i=0;i<Tracks;++i) {
            out.origin(TakeOnly,i);
            Capture* rec=recording && (recordMask & (1u<<i)) && !stepRecording ? &capture[i] : 0;
            players[i].play(out,song.tracks[i],(mask&(1u<<i)) && (sources(i)&TakeOnly),positionOf(clock),rec);
        }
        out.origin(NoSource);
        generators(position);
    }
    void start(bool resume,bool external=false) {
        // REC can precede the master's START. At phase zero keep the armed
        // take and the first onset instead of closing and retriggering them.
        if (external && !resume && song.slave && recording && running &&
            !clock.position && !clock.remainder) {
            clock.lastPulse=clock.stamp=now;
            return;
        }
        if (dj.paused && resume && dj.done) { stop(); return; }
        const bool pausedResume=resume && dj.paused;
        endDJ(resume);
        if (running && resume) return;
        if (recording && !resume) finishRecord();
        for (int i=0;i<Tracks;++i) {
            if (!pausedResume || i!=active) lanes[i].release(out);
            finishPulse(i); performance[i].started=false;
        }
        // A first CONTINUE still sends FB, but has no saved phase to resume.
        if (!resume || !hasPosition) {
            hasPosition=true;
            clock.rewind(now);
            for (int i=0;i<Tracks;++i) {
                players[i].end(out); players[i].rewind(song.tracks[i].take);
                lanes[i].rewind(song.tracks[i].patterns.current());
            }
        }
        clock.lastPulse=clock.stamp=now;
        running=true;
        if (!external && song.transportOut) out.realtime(resume ? 0xfb : 0xfa);
        playTo(clock.position);
    }
    void stop(bool external=false,bool panic=false) {
        endDJ(false);
        replaceMask=0;
        finishRecord();
        if (running && !external && song.transportOut) out.realtime(0xfc);
        running = recording = chords.learning = false;
        preview.rewind(now);
        silence(panic);
        out.cancel(Together,-1,true);
    }
    void tickTo(u32 ms,bool frame=false) {
        if (int(ms-now)<0 || (!frame && ms==now)) return;
        now=ms;
        if (auditionVoice.dest && due(now,auditionUntil)) out.off(auditionVoice);
        if (!running) {
            if (ms-preview.stamp>500) {
                for (int i=0;i<Tracks;++i) { finishPulse(i); performance[i].started=false; }
                preview.rewind(ms);
            }
            if (!song.slave) generators(preview.advance(ms,song.bpm));
            else {
                preview.stamp=ms;
                if (ms-preview.lastPulse>750) {
                    for (int i=0;i<Tracks;++i) if (performance[i].size) {
                        resetGenerators(i);
                        toast("CLOCK LOST");
                    }
                }
            }
            return;
        }
        if (song.slave) {
            if (ms-clock.lastPulse>750) { stop(); toast("CLOCK LOST"); }
            return;
        }
        if (ms-clock.stamp>500) { stop(); toast("TIMER GAP"); return; }
        const u32 end=clock.advance(ms,song.bpm);
        while (due(end,clock.clockAt)) {
            if (song.clockOut) out.realtime(0xf8);
            clock.clockAt+=Pulse;
        }
        playTo(end);
    }
    void realtime(u8 status) {
        if (status==0xf8 && song.slave) {
            clock.lastPulse=now;
            if (running) {
                // Keep the internal deadline in phase for CONTINUE after slave mode.
                clock.position+=Pulse;
                clock.clockAt+=Pulse;
                playTo(clock.position);
            }
            else { preview.lastPulse=now; preview.position+=Pulse; generators(preview.position); }
        } else if (song.transportIn) {
            if (status==0xfa || status==0xfb) start(status==0xfb,true);
            if (status==0xfc) stop(true);
        }
    }
    void applyTransport(bool enabled) {
        if (running && song.transportOut && !enabled) out.realtime(0xfc);
        if (running && !song.transportOut && enabled) out.realtime(0xfb);
        song.transportOut=enabled;
    }
    void followClock() {
        song.transportAuto=1;
        applyTransport(song.clockOut && !song.transportIn);
    }
    void clockOption(unsigned k,bool enabled) {
        if (k==0) {
            if (enabled==bool(song.slave)) return;
            // Keep musical phase and held voices when switching the pulse
            // source. The existing external-clock watchdog still applies.
            clock.stamp=clock.lastPulse=preview.stamp=preview.lastPulse=now;
            song.slave=enabled;
            if (enabled) song.clockOut=0;
        }
        if (k==1) song.clockOut=!song.slave && enabled;
        if (k==2) {
            song.transportIn=enabled;
            if (enabled) applyTransport(false);
        }
        if (k==3) {
            song.transportAuto=0;
            applyTransport(!song.transportIn && enabled);
        } else if (song.transportAuto) followClock();
    }
    void snapshot() { if (dj.paused) stop(); saved.music=true; edit.save(track().patterns,active); }
    void restore(bool redo) {
        if (dj.paused) stop();
        if (!edit.swap(track().patterns,active,redo)) { toast("HISTORY EMPTY"); return; }
        lanes[active].release(out);
        saved.music=true;
        toast(redo ? "REDO" : "UNDO");
    }
    void chooseBank(int id) {
        int selected=limit(id,0,Banks-1);
        if (selected==track().patterns.selected) return;
        if (dj.paused) stop();
        track().patterns.selected=selected;
        edit.cursor=limit(edit.cursor,0,pattern().length-1);
        edit.tone=0;
        lanes[active].release(out);
    }
    void seqNote(int k,int v) {
        Track& t=track();
        int pitch=(t.mode==Drums ? 36 : 53)+k+t.octave*12;
        if (pitch<0 || pitch>127) { toast("OUT OF RANGE"); return; }
        Step& st=step();
        u8 pitches[Voices];
        int n=t.chord.expand(pitches,pitch,harmonizes(active)),missing=0;
        for (int j=0;j<n;++j) if (st.find(pitches[j])<0) ++missing;
        if (st.count+missing>Voices) { toast("STEP FULL"); return; }
        snapshot();
        edit.tone=0;
        for (int j=0;j<n;++j) {
            int existing=st.find(pitches[j]);
            if (!missing) st.erase(existing);
            else if (existing<0) edit.tone=st.put(pitches[j],t.velocity?t.velocity:v);
        }
    }
    void seqTurn(int k,int d) {
        Step& st=step();
        if (k==0) { edit.cursor=limit(edit.cursor+d,0,pattern().length-1); edit.tone=0; }
        if (k==1) {
            if (edit.tone>=st.count) { toast("ADD A NOTE FIRST"); return; }
            snapshot();
            Tone& t=st.tones[edit.tone];
            t.velocity=limit(t.velocity+d,1,127);
        }
        if (k==2) { snapshot(); st.gate=limit((st.gate?st.gate:track().gate)+d,1,100); }
        if (k==3) chooseBank(track().patterns.selected+d);
    }
    void patternTurn(int k,int d) {
        Pattern& p=pattern();
        Step& st=step();
        if (router.tab==4) {
            if (k==3) { menuAction=limit(menuAction+d,0,1); return; }
            snapshot();
            if (k==0) {
                p.resize(p.length+d);
                if (edit.cursor>=p.length) { edit.cursor=p.length-1; edit.tone=0; }
            }
            if (k==1) p.rate=limit(p.rate+d,0,Rates-1);
            if (k==2) p.swing=limit(p.swing+d,0,50);
        } else if (router.tab==5) {
            snapshot();
            if (k==0) st.micro=limit(st.micro+d,-24,24);
            if (k==1) st.chance=limit(st.chance+d,0,100);
            if (k==2) st.repeat=limit(st.repeat+d,1,8);
            if (k==3) st.tie=d>0;
        } else if (router.tab==6) {
            if (k==0) { track().transpose=limit(track().transpose+d,-48,48); return; }
            snapshot();
            if (k==1) { st.ccOn=1; st.cc=limit(st.cc+d,0,119); }
            if (k==2) { st.ccOn=1; st.value=limit(st.value+d,0,127); }
            if (k==3 && edit.tone<st.count) {
                Tone& n=st.tones[edit.tone];
                n.length=limit(n.length+d*10,0,65535);
            }
        }
    }
    void patternButton(int k) {
        if (router.tab==4 && k==Click+3) {
            if (menuAction) { eraseCurrent(false); return; }
            int target=track().patterns.selected+1;
            if (target>=Banks) { toast("LAST PATTERN"); return; }
            if (populated(track().patterns.banks[target]) &&
                !confirmEdit(DuplicatePattern,"RED AGAIN / REPLACE NEXT PATTERN")) return;
            const Pattern& source=pattern(); chooseBank(target); snapshot();
            pattern()=source; edit.cursor=edit.tone=0;
            toast("COPIED TO NEXT PATTERN");
        }
        if (router.tab==5 && k==Click+3) { snapshot(); step().tie^=1; }
        if (router.tab==6 && k==Click+3) { snapshot(); step().ccOn^=1; }
    }
    void seqAction(int k,bool shift) {
        Step& st=step();
        if (k==Click) { edit.through=!edit.through; toast(edit.through?"LIVE INPUT":"NOTE ENTRY"); }
        if (k==Click+1 && st.count) edit.tone=(edit.tone+1>=st.count)?0:edit.tone+1;
        if (k==Click+2 && st.gate) { snapshot(); st.gate=0; }
        if (k==Lift) {
            edit.stepClip=st; edit.stepValid=true;
            if (!shift) { snapshot(); st.init(); edit.tone=0; }
            toast(shift?"STEP COPIED":"STEP CUT");
        }
        if (k==Drop) {
            if (!edit.stepValid) { toast("CLIP EMPTY"); return; }
            snapshot(); st=edit.stepClip; edit.tone=0;
        }
    }
