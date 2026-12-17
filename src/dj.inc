// Member functions of Studio. Pause freezes the existing transport. An
// explicit key advances the same cursor to one sounding onset, never a copy.
    void pauseDJ() {
        if (song.transportOut) out.realtime(0xfc);
        running=false;
        Lane& lane=lanes[active];
        u8 pending=lane.repeats;
        silence(false);
        out.cancel(Together,-1,true);
        // PLAY without touching a key continues any remaining ratchets.
        lane.repeats=pending;
        dj.paused=true; dj.done=false;
        preview.rewind(now); message.n=0;
    }
    void endDJ(bool resume,bool completed=false) {
        if (!dj.paused) return;
        out.origin(mode==Sequencer?PatternOnly:TakeOnly,active);
        dj.releaseAll(out);
        out.origin(NoSource);
        if (!completed) out.cancel(Together,active);
        dj.paused=dj.done=false;
        if (resume) {
            if (mode==Recorder) players[active].skipPast(track().take);
        } else {
            hasPosition=false;
            clock.rewind(now);
            lanes[active].rewind(pattern());
            players[active].rewind(track().take);
        }
    }
    void manualClock(u32 tick,u32 remainder=0) {
        clock.position=tick;
        clock.remainder=remainder;
        // A manual jump never generates a retrospective burst of F8.
        clock.clockAt=tick+Pulse-modulo(tick,Pulse);
    }
    int nextStepOffset(const Pattern& p,const Lane& lane) const {
        if (lane.finished) return -1;
        int n=lane.index;
        if (n<p.first() || n>=p.last()) n=p.first();
        for (int skip=0;skip<p.last()-p.first();++skip) {
            if (p.steps[n].count) return skip;
            if (++n>=p.last()) {
                if (!p.loop) break;
                n=p.first();
            }
        }
        return -1;
    }
    bool manualStep(int k) {
        Pattern& p=pattern();
        Lane& lane=lanes[active];
        int skip=nextStepOffset(p,lane);
        if (skip<0) return false;
        while (skip--) lane.advanceCursor(p);
        manualClock(lane.next);
        lane.advanceCursor(p);
        const Step& st=p.steps[lane.head];
        const Track& t=track();
        if (st.ccOn) {
            if (st.cc==64) out.pedal(dj.pedals[k],t.address(),st.value);
            else out.cc(t.address(),st.cc,st.value);
        }
        // The finger controls duration. Gate, tie, chance, mono and
        // repeated strokes do not remove voices from the stored chord.
        for (int j=0;j<st.count;++j) {
            const Tone& n=st.tones[j];
            dj.attack(out,k,t.address(),int(n.pitch)+t.transpose,n.velocity);
        }
        dj.done=!p.loop && nextStepOffset(p,lane)<0;
        return true;
    }
    int nextOnset(const Take& t,unsigned from) const {
        for (unsigned j=from;j<t.count && t.points[j].time<t.last();++j)
            if (t.points[j].time>=t.first() && t.points[j].attack()) return int(j);
        return -1;
    }
    bool manualTake(int k) {
        Track& tr=track();
        Take& t=tr.take;
        TakePlayer& player=players[active];
        int i=nextOnset(t,player.next);
        if (i<0 && t.loop) i=nextOnset(t,t.at(t.first()));
        if (i<0) return false;
        const u32 at=t.points[i].time;
        while (i<t.count && t.points[i].time==at) {
            const Point& e=t.points[i++];
            if (e.attack()) dj.attack(out,k,tr.address(),int(e.a)+tr.transpose,e.b);
        }
        player.next=i;
        // Rebase at the start of this pass. The next automatic attack
        // retains its exact programmed distance, including fractional ticks.
        player.base=0;
        const u32 rel=at-t.first();
        manualClock(rel/PerTick,(rel%PerTick)*480);
        dj.done=!t.loop && nextOnset(t,player.next)<0;
        return true;
    }
    void followDJ() {
        if (mode==Sequencer) {
            unsigned head=lanes[active].head;
            edit.cursor=steps[active]=head<pattern().length?head:pattern().first();
            edit.tone=0;
            if (page!=Editor) return;
            roll.time=edit.cursor*cell();
        } else {
            takeTime[active]=players[active].time(track().take,positionOf(clock));
            roll.time=takeTime[active];
            if (page!=Editor) return;
        }
        roll.automation=roll.ranging=false;
        roll.deselect();
        if (mode==Sequencer) locatePattern(true);
        else roll.locate(track().take,true);
    }
    void djDown(int k) {
        if (dj.pressed(k) || dj.done) return;
        if (!audible(active)) { toast("TRACK MUTED"); return; }
        out.origin(mode==Sequencer?PatternOnly:TakeOnly,active);
        bool fired=mode==Sequencer?manualStep(k):manualTake(k);
        out.origin(NoSource);
        if (!fired) { stop(); toast("END / NO MORE NOTES"); return; }
        dj.down|=1u<<k;
        followDJ(); message.n=0;
    }
    void djUp(int k) {
        out.origin(mode==Sequencer?PatternOnly:TakeOnly,active);
        dj.release(out,k);
        out.origin(NoSource);
        // Preserve a quick last down/up pair captured in the same frame.
        if (!dj.down && dj.done) { endDJ(false,true); toast("END"); }
    }
