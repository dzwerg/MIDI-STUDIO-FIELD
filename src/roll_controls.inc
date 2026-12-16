    void reseek(int i) {
        TakePlayer& player=players[i];
        player.end(out);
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
        int i=roll.log.restore(song.tracks,redo,roll.work);
        if (i<0) { toast("TAKE HISTORY EMPTY"); return; }
        saved.music=true;
        active=i;
        reseek(i);
        roll.open(track().take);
        toast(redo?"TAKE REDO":"TAKE UNDO");
    }
    void addRoll(int pitch,int vel) {
        if (!roll.insert(track().take,pitch,vel)) { toast("NO ROOM / END OF TAKE"); return; }
        commitRoll();
    }
    void turnRoll(int k,int d,bool shift,unsigned mods) {
        Take& t=track().take;
        bool fine=mods&(1u<<k);
        if (shift && (k==0 || k==1)) {
            if (k==0) roll.time=limit(int(roll.time)+d*int(roll.width()),0,LastTime-1);
            else roll.pitch=limit(roll.pitch+d,0,127);
            roll.deselect(); roll.focus=Events;
        } else if (shift && k==3) roll.zoom=limit(roll.zoom+d,0,4);
        else if (!shift && k==0) {
            if (fine) roll.grid=limit(roll.grid+d,0,Rates-1);
            else roll.browse(t,d);
        } else if (!roll.selected && roll.focus>=t.count) {
            if (roll.automation && k==2) roll.cc=limit(roll.cc+d,0,119);
            if (roll.automation && k==3) roll.value=limit(roll.value+d,0,127);
            if (!roll.automation && k==3) roll.velocity=limit(roll.velocity+d,1,127);
            if (!roll.automation && k==2) roll.pitch=limit(roll.pitch+d,0,127);
        } else {
            const int action=shift?Transpose:k==1?MoveTime:k==2?ChangeLength:ChangeValue;
            if (roll.change(t,action,d,fine)) commitRoll(action+1);
            else toast("EDIT LIMIT");
        }
    }
    void rollAction(int k,bool shift) {
        Take& t=track().take;
        if (k==Click) {
            if (shift) roll.group(t,false);
            else roll.toggle(t);
        }
        if (k==Click+1) {
            roll.automation=!roll.automation;
            roll.deselect(); roll.seek(t);
        }
        if (k==Click+2) {
            if (roll.change(t,Quantize,0)) { commitRoll(); toast("QUANTIZED"); }
            else toast("NO CHANGE");
        }
        if (k==Click+3) {
            if (shift && roll.automation) { toast("CHORD / SWITCH TO NOTES"); return; }
            if (shift) roll.group(t,true);
            else addRoll(roll.pitch,roll.velocity);
        }
        if (k==Left || k==Right) {
            roll.time=limit(int(roll.time)+(k==Left?-1:1)*int(roll.span()/2),0,LastTime-1);
            roll.deselect(); roll.focus=Events;
        }
        if (k==Lift || (k==Cut && shift)) {
            if (!roll.selected && roll.focus>=t.count) { toast("SELECT EVENTS"); return; }
            roll.copy(t);
            if (k==Lift) toast("COPIED");
        }
        if (k==Cut) {
            if (roll.erase(t)) { commitRoll(); toast(shift?"CUT":"DELETED"); }
            else toast("SELECT EVENTS");
        }
        if (k==Drop) {
            if (!roll.paste(t)) { toast(roll.clip.count?"NO ROOM / END OF TAKE":"CLIP EMPTY"); return; }
            commitRoll();
            toast("PASTED");
        }
    }

    void applyTool() {
        switch (section) {
        case 0: rollAction(Click,false); break;
        case 1: rollAction(Click+3,true); break;
        case 2: rollAction(Click,true); break;
        case 3: rollAction(Click+2,false); break;
        case 4: rollAction(Lift,false); break;
        case 5: rollAction(Cut,true); break;
        case 6: rollAction(Drop,false); break;
        case 7: rollAction(Click+1,false); break;
        case 8: restoreRoll(false); break;
        case 9: restoreRoll(true); break;
        }
    }
