    void reseek(int i) {
        if (dj.paused) stop();
        TakePlayer& player=players[i];
        releasePlayback(i,TakeOnly);
        out.cancel(TakeOnly,i);
        Take& t=song.tracks[i].take;
        player.rewind(t);
        u32 pos=positionOf(clock);
        if (t.loop && t.span()) player.base=pos-modulo(pos,t.span());
        // Keep the transport position for Continue. A normal Play rewinds.
        while (player.next<t.count && t.points[player.next].time<=player.time(t,pos)) ++player.next;
    }
    void commitRoll(int kind=0) {
        saved.music=true;
        roll.commit(track().take,active,now,kind);
        reseek(active);
    }
    void restoreRoll(bool redo) {
        if (recording) { toast("FINISH REC FIRST"); return; }
        if (!roll.log.restore(track().take,active,redo,roll.work)) { toast("TAKE HISTORY EMPTY"); return; }
        saved.music=true;
        reseek(active);
        roll.open(track().take);
        if (roll.focus==Events) roll.seek(track().take);
        toast(redo?"TAKE REDO":"TAKE UNDO");
    }
    void addRoll(int pitch,int vel) {
        if (mode==Sequencer) { insertTone(pitch,vel); return; }
        if (!roll.insert(track().take,pitch,vel)) { toast("NO ROOM / END OF TAKE"); return; }
        commitRoll();
    }
    void audition() {
        out.off(auditionVoice);
        int pitch=roll.pitch+track().transpose;
        if (!audible(active) || pitch<0 || pitch>127 || roll.automation) return;
        out.on(auditionVoice,track().address(),pitch,roll.velocity);
        auditionUntil=now+180;
    }
    void moveRoll(int d) {
        if (mode==Sequencer) { movePatternCursor(d); return; }
        roll.time=limit(int(roll.time)+d*int(roll.increment()),0,LastTime-1);
        roll.locate(track().take);
    }
    void turnRoll(int k,int d,bool shift) {
        PianoRoll& r=roll;
        Take& t=track().take;
        if (!r.selected || shift) {
            if (k==0) moveRoll(d);
            if (k==1) {
                if (r.automation) r.cc=limit(r.cc+d,0,119);
                else r.pitch=limit(r.pitch+d,0,127);
                if (mode==Sequencer) locatePattern(); else r.locate(t);
            }
            if (k==2 && !r.automation)
                r.length=limit(int(r.noteLength())+d*int(r.increment()),1,LastTime);
            if (k==3) {
                if (r.automation) r.value=limit(r.value+d,0,127);
                else r.velocity=limit(r.velocity+d,1,127);
            }
            return;
        }
        int action=k==0?MoveTime:k==1?(r.automation?ChangeLength:Transpose):k==2?ChangeLength:ChangeValue;
        if (r.automation && k==2) return;
        if (mode==Sequencer) { patternChange(action,d); return; }
        if (!r.change(t,action,d,!r.snap)) { toast("EDIT LIMIT"); return; }
        commitRoll(action+1);
    }
    void rollAction(int k,bool shift) {
        PianoRoll& r=roll;
        Take& t=track().take;
        if (mode==Sequencer && k!=Click+1 && k!=Click+2 && k!=Click+3) {
            patternAction(k,shift);
            return;
        }
        if (k==Click) {
            if (r.focus>=t.count) { toast("NO EVENT HERE"); return; }
            r.toggle(t);
            if (r.marked[r.focus]) {
                u32 at=r.time; r.follow(t); r.time=at;
            }
        }
        if (k==Click+1) audition();
        if (k==Click+2) { r.snap=!r.snap; toast(r.snap?"GRID ON":"GRID OFF"); }
        if (k==Click+3) addRoll(r.pitch,r.velocity);
        if (k==Left || k==Right) {
            int d=k==Left?-1:1;
            if (shift) r.browse(t,d);
            else moveRoll(d);
        }
        if (k==Lift) {
            if (!r.selected && r.focus>=t.count) { toast("SELECT EVENTS"); return; }
            r.copy(t);
            if (!shift && r.erase(t)) commitRoll();
            toast(shift?"COPIED":"CUT");
        }
        if (k==Cut) {
            if (!r.split(t)) { toast("NO SPLIT / CHECK SPACE"); return; }
            u32 at=r.time;
            commitRoll(); r.time=at; r.locate(t);
            toast("SPLIT");
        }
        if (k==Drop) {
            if (!r.paste(t)) { toast(r.clip.count?"NO ROOM / END OF TAKE":"CLIP EMPTY"); return; }
            commitRoll(); toast("PASTED");
        }
    }
    void takeLoop(int key) {
        Take& t=track().take;
        u32 in=t.in, end=t.out;
        bool on=t.loop;
        if (key==0) in=roll.time;
        if (key==1) end=roll.time;
        if (key==2) on=!on;
        u32 limitTime=end?end:t.duration;
        if ((key==1 && !end) || in>=limitTime || limitTime>LastTime ||
            (limitTime-in<PerTick && (key!=2 || on))) { toast("CHECK LOOP BOUNDS"); return; }
        roll.log.save(t,active,now);
        if (running || dj.paused) stop();
        t.in=in; t.out=end; t.loop=on;
        if (end>t.duration) t.duration=end;
        saved.music=true;
    }
    void applyTool() {
        Take& t=track().take;
        PianoRoll& r=roll;
        if (mode==Sequencer) { patternTool(); return; }
        switch (section) {
        case SelectChord:
            if (r.automation) { toast("CHORD / SWITCH TO NOTES"); return; }
            r.group(t,true); break;
        case SelectRange: {
            if (!r.ranging) {
                r.anchor=r.time; r.deselect(); r.ranging=true;
                toast("MOVE TO RANGE END"); setup=false; return;
            }
            r.deselect(); r.ranging=false;
            const u32 right=r.time>r.anchor?r.time:r.anchor;
            for (int i=0;i<t.count;++i) {
                const Point& e=t.points[i];
                if (r.shown(e) && e.time>=minU(r.time,r.anchor) && e.time<=right) {
                    r.marked[i]=1; ++r.selected;
                }
            }
            break;
        }
        case SelectAll: r.group(t,false); break;
        case Deselect: r.deselect(); r.ranging=false; break;
        case SnapNotes:
            if (r.change(t,Quantize,0)) { commitRoll(); toast("QUANTIZED"); }
            else toast("NO CHANGE");
            break;
        case SwitchCC: r.automation=!r.automation; r.ranging=false; r.deselect(); r.locate(t,true); break;
        case Undo: restoreRoll(false); break;
        case Redo: restoreRoll(true); break;
        }
        setup=false;
    }
