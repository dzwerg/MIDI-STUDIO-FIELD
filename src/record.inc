    bool armed(int i) const {
        return recording ? bool(recordMask&(1u<<i)) : (mode==Concert && song.manualArm) ? bool(song.tracks[i].arm) : i==active;
    }
    void toggleArm(int i) {
        if (recording) { toast("FINISH REC FIRST"); return; }
        if (!song.manualArm) {
            for (int j=0;j<Tracks;++j) song.tracks[j].arm=j==active;
            song.manualArm=1;
        }
        song.tracks[i].arm^=1;
        toast(song.tracks[i].arm?"ARMED / MANUAL":"DISARMED / MANUAL");
    }
    void finishRecord() {
        if (!recording) return;
        for (int i=0;i<Tracks;++i) if (recordMask & (1u<<i)) {
            Take& take=song.tracks[i].take;
            if (!stepRecording) {
                capture[i].finish(take,players[i].time(take,positionOf(clock)));
                players[i].next=0;
                u32 pos=players[i].time(take,positionOf(clock));
                while (players[i].next<take.count && take.points[players[i].next].time<=pos)
                    ++players[i].next;
            }
        }
        // REC can run while a mixer, clock or browser covers the editor.
        // Inserting events invalidates both selection indices and FIFO pairs.
        if (mode==Recorder && returnPage==Editor && armed(active))
            roll.open(track().take);
        stepRecording=false;
        recordMask=0;
        recording=false;
        toast("TAKE CLOSED");
    }
    void recordButton(bool dub) {
        if (recording) {
            // A view change cannot transfer a running take to another lane.
            if (mode==Recorder && !armed(active)) stop();
            else finishRecord();
            return;
        }
        if (mode==Live) enter(Recorder);
        stepRecording=mode==Sequencer;
        u32 mask=0;
        u8 occupied=0;
        for (int i=0;i<Tracks;++i) if (armed(i)) {
            mask|=1u<<i;
            if (stepRecording || dub) continue;
            const Track& t=song.tracks[i];
            const Take& take=t.take;
            if (t.recMode==Replace && take.count) occupied|=1u<<i;
            if (t.recMode==Loop && !take.out && !take.in && take.count &&
                take.points[take.count-1].time>u32(t.bars)*Bar) {
                cancelConfirm();
                toast("LOOP TOO SHORT"); return;
            }
        }
        if (!mask) { toast("ARM A TRACK / MIXER"); return; }
        if (occupied && occupied!=replaceMask) {
            replaceMask=occupied;
            message.n=0;
            return;
        }
        replaceMask=0;
        if (page==Editor) enter(mode);
        if (stepRecording) {
            enter(Sequencer);
            edit.through=false;
        } else {
            // Shift+REC bypasses replacement on every armed track. Only the
            // selected, armed track adopts the OVERDUB setting in its UI.
            if (dub && (mask&(1u<<active))) track().recMode=Overdub;
            saved.music=true;
            for (int i=0;i<Tracks;++i) if (mask & (1u<<i)) {
                Track& t=song.tracks[i];
                Take& take=t.take;
                roll.log.save(take,i,now);
                players[i].end(out);
                capture[i].begin();
                if (!dub && t.recMode==Replace) take.reset();
                if (!dub && t.recMode==Loop) {
                    if (!take.out && !take.in) take.duration=t.bars*Bar;
                    take.loop=1;
                }
                players[i].rewind(take);
                if (running) {
                    u32 elapsed=positionOf(clock);
                    if (take.loop && take.span()) players[i].base=elapsed-modulo(elapsed,take.span());
                    players[i].next=take.at(players[i].time(take,elapsed));
                }
            }
            if (!running) start(false);
        }
        recording=true;
        recordMask=mask;
        toast("RECORDING");
    }
    void record(unsigned i,u8 type,u8 a,u8 b,u32 tick=~0u) {
        if (!recording || !(recordMask&(1u<<i)) || stepRecording) return;
        Take& take=song.tracks[i].take;
        u32 absolute=tick==~0u?positionOf(clock):tick*PerTick;
        u32 at=players[i].time(take,absolute);
        if (at>=LastTime) { finishRecord(); toast("TIME LIMIT"); return; }
        Point point={at,type,a,b,1};
        if (capture[i].write(take,point,song.tracks[i].quant)) {
            if (capture[i].lastIndex<players[i].next) ++players[i].next;
        } else if (capture[i].full) {
            finishRecord();
            toast("TAKE FULL");
        }
    }
    void recorderTurn(int k,int d) {
        Track& t=track();
        if (k==0) {
            takeTime[active]=limit(int(takeTime[active])+d*int(roll.width()),0,LastTime-1);
            roll.time=takeTime[active];
        } else if (k==3) {
            takeZoom[active]=limit(takeZoom[active]+d,0,4);
            roll.zoom=takeZoom[active];
        } else if (recording) toast("FINISH REC FIRST");
        else if (k==1) t.recMode=limit(t.recMode+d,Replace,Loop);
        else if (k==2) t.quant=limit(t.quant+d,0,Rates);
    }
    void advanceStep() {
        if (page!=Sequencer || setup || !recording || !stepRecording || !(recordMask&(1u<<active))) return;
        for(int k=0;k<Keys;++k) if (keyDown[k]) return;
        edit.cursor=edit.cursor+1<pattern().length ? edit.cursor+1 : 0;
        edit.tone=0;
    }
