// Member functions of Studio. Modes own the sound, panels only edit it.
    void trackTurn(int k,int d) {
        Track& t=track();
        if (k==0 && (d>0)!=bool(t.mute)) trackClick(0);
        if (k==1 && (d>0)!=bool(t.solo)) trackClick(1);
        if (k==2) chooseSource(active,limit(t.source+d,NoSource,Together));
        if (k==3) {
            int state=t.arp.enabled+2*t.chord.enabled;
            int next=limit(state+d,0,3);
            if (next!=state) {
                if (mode==Concert) {
                    resetGenerators(active);
                    router.thru[active].release(out);
                }
                t.arp.enabled=next&1;
                t.chord.enabled=next>>1;
            }
        }
    }
    void trackClick(int k) {
        if (k<=1) {
            const u32 before=audibleMask();
            if (k==0) track().mute^=1;
            else track().solo^=1;
            updateAudible(before);
        }
        if (k==2) toggleArm(active);
        if (k==3) {
            if (recording) { toast("FINISH REC FIRST"); return; }
            song.manualArm=0;
            toast("REC FOLLOWS TRACK");
        }
    }

    void soundButton(int sound,bool shift) {
        help=false;
        if (page==Editor && musicalRoll() && !setup && sound<=Recorder) {
            if (mode==Sequencer) patternLoop(sound); else takeLoop(sound);
            return;
        }
        if (sound==Editor) {
            if (shift && page==Editor && musicalRoll()) {
                setup=!setup; section=roll.ranging?int(SelectRange):0; message.n=0; clear(residue); return;
            }
            if (shift) { overlay(Routing); return; }
            if (page==Editor) enter(mode);
            else enter(Editor);
            return;
        }
        if (sound==Projects) {
            if (page==Projects && contextFiles==shift) { overlay(Projects); return; }
            rememberView();
            enter(Projects);
            contextFiles=shift;
            if (shift) toggleMidiFiles();
            return;
        }
        enter(sound);
    }
    void arrow(int d,bool shift) {
        if (page==Routing) {
            int pages=mode==Sequencer?7:mode==Recorder?5:4;
            router.tab=(router.tab+pages+d)%pages;
            router.learn=menuAction=0;
        } else if (page==Editor && mode==Live) {
            section^=1;
        } else if (page==Editor && musicalRoll()) {
            if (!setup) rollAction(d>0?Right:Left,shift);
        } else if (page==Projects || page==Settings || page==TrackList) return;
        else {
            Track& t=track();
            t.octave=limit(t.octave+d,-4,4);
            Text value;
            toast(value.start("OCTAVE ").num(t.octave).data);
        }
        clear(residue);
    }
    void keyboardTurn(int k,int d) {
        Track& t=track();
        if (k==0) t.mode=limit(t.mode+d,Poly,Drums);
        if (k==1) t.velocity=limit(t.velocity+d,0,127);
        if (k==2) t.transpose=limit(t.transpose+d,-48,48);
        if (k==3) t.octave=limit(t.octave+d,-4,4);
    }
    void editorTurn(int k,int d,bool shift) {
        Track& t=track();
        if (mode==Live) {
            if (section) keyboardTurn(k,d);
            else {
                if (t.cc[k]==64 && manualPedals[active]) out.lift(manualPedals[active]);
                t.cc[k]=limit(t.cc[k]+d,0,119);
            }
        }
        if (musicalRoll()) {
            if (!setup) { turnRoll(k,d,shift); return; }
            if (k==0) section=limit(section+d,0,ToolCount-1);
            if (k==1) {
                if (mode==Sequencer && roll.selected) patternChange(Transpose,d);
                else if (mode==Recorder && roll.selected && roll.change(t.take,Transpose,d)) commitRoll(Transpose+1);
                else toast("SELECT NOTES / CHECK RANGE");
            }
            if (k==2) {
                roll.grid=limit(roll.grid+d,0,Rates-1);
                if (mode==Recorder) takeGrid[active]=roll.grid;
            }
            if (k==3) roll.zoom=limit(roll.zoom+d,0,4);
        }
        if (mode==Arp) arpTurn(k,d,true);
        if (mode==Chord) chordTurn(k,d);
        if (mode==Concert) keyboardTurn(k,d);
    }
    void turnControl(int k,int d,bool shift) {
        if (page==Editor) editorTurn(k,d,shift);
        else if (page==TrackList || page==Concert) trackTurn(k,d);
        else if (page==Sequencer) seqTurn(k,d);
        else if (page==Recorder) recorderTurn(k,d);
        else if (page==Routing) {
            if (router.tab<4) routeTurn(k,d);
            else if (mode==Sequencer) patternTurn(k,d);
            else if (k==0 && !recording) track().bars=limit(track().bars+d,1,128);
        }
        else if (page==Projects && midiFiles.visible) midiFiles.turn(k,d);
        else if (page==Projects) projectTurn(k,d);
        else if (page==Arp) arpTurn(k,d,false);
        else if (page==Chord) {
            ChordConfig& chord=track().chord;
            Shape& shape=chord.current();
            if (k==0) chord.selected=limit(chord.selected+d,0,Banks-1);
            if (k==1) shape.inversion=limit(shape.inversion+d,1-shape.count,shape.count-1);
            if (k==2) shape.octave=limit(shape.octave+d,-4,4);
            if (k==3) shape.velocity=limit(shape.velocity+d,0,127);
        }
        else if (page==Settings) {
            if (shift) song.bpm=limit(song.bpm+d,30,300);
            else if (d>0 && (k==0 || k==2) && !inputAvailable) toast("NO USB RX");
            else clockOption(k,d>0);
        } else if (shift && k==3) bendTurn(d);
        else liveTurn(k,d);
    }
    void editorButton(int k,bool shift) {
        if (musicalRoll()) {
            if (!setup) { rollAction(k,shift); return; }
            if (k==Click+3) applyTool();
        }
        if (mode==Chord) chordAction(k,shift);
        if (mode==Arp && k==Click+1) arpAction(k);
    }
    void buttonControl(int k,bool shift) {
        if (page==Editor) { editorButton(k,shift); return; }
        if (page==Sequencer) { seqAction(k,shift); return; }
        if (page==Chord && (k==Lift || k==Drop)) { chordAction(k,shift); return; }
        if (k<Click || k>=Click+4) return;
        if (page==TrackList || page==Concert) { trackClick(k-Click); return; }
        if (page==Projects) {
            if (midiFiles.visible) fileAction(k);
            else projectAction(k);
            return;
        }
        if (page==Arp && k==Click+3) arpAction(k);
        if (page==Routing) {
            if (router.tab<4) routeAction(k);
            else if (mode==Sequencer) patternButton(k);
            else if (k==Click+3) eraseCurrent(true);
        }
        if (page==Settings) {
            int n=k-Click;
            if (shift && n==3) { followClock(); return; }
            bool value=n==0?song.slave:n==1?song.clockOut:n==2?song.transportIn:song.transportOut;
            if (!value && (n==0 || n==2) && !inputAvailable) toast("NO USB RX");
            else clockOption(n,!value);
        }
    }
