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
        stepRecording=false;
        recordMask=0;
        recording=false;
        toast("TAKE CLOSED");
    }
    void recordButton(bool dub) {
        if (recording) { finishRecord(); return; }
        if (mode==Live) enter(Recorder);
        stepRecording=mode==Sequencer || track().recMode==StepRecord;
        u32 mask=0;
        for (int i=0;i<Tracks;++i) if (armed(i)) mask|=1u<<i;
        if (!mask) { toast("ARM A TRACK / MIXER"); return; }
        if (dub && mode!=Sequencer) { track().recMode=Overdub; stepRecording=false; }
        if (!stepRecording && track().recMode==Replace) {
            u8 occupied=0;
            for (int i=0;i<Tracks;++i)
                if ((mask&(1u<<i)) && song.tracks[i].take.count) occupied|=1u<<i;
            if (occupied && (!replacing() || occupied!=replaceMask)) {
                replaceMask=occupied;
                replaceUntil=now+3500;
                message.n=0;
                return;
            }
        }
        replaceMask=0;
        if (page==Editor) enter(Recorder);
        if (stepRecording) {
            enter(Sequencer);
            edit.through=false;
        } else {
            const unsigned length=track().bars*Bar;
            if (track().recMode==Loop) {
                for (int i=0;i<Tracks;++i) if (mask & (1u<<i)) {
                    const Take& take=song.tracks[i].take;
                    if (!take.out && !take.in && take.count && take.points[take.count-1].time>length) {
                        toast("LOOP TOO SHORT"); return;
                    }
                }
            }
            saved.music=true;
            for (int i=0;i<Tracks;++i) if (mask & (1u<<i)) {
                Take& take=song.tracks[i].take;
                roll.log.save(take,i,now);
                players[i].end(out);
                capture[i].begin();
                if (track().recMode==Replace) take.reset();
                if (track().recMode==Loop) {
                    if (!take.out && !take.in) take.duration=length;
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
        if (k==0) select(limit(active+d,0,Tracks-1));
        if (k==1) routeChannel(track().channel+d);
        if (k==2 && (d>0)!=armed(active)) toggleArm(active);
        if (k==3 && (d>0)!=bool(track().source&TakeOnly)) chooseSource(active,track().source^TakeOnly);
    }
    void recorderClick(int k) {
        if (k==0) openSetup();
        if (k==1) trackClick(3);
        if (k==2) toggleArm(active);
        if (k==3) chooseSource(active,track().source^TakeOnly);
    }
    void recTurn(int k,int d) {
        if (recording) { toast("FINISH REC FIRST"); return; }
        if (k==0) track().recMode=limit(track().recMode+d,0,StepRecord);
        if (k==1) track().bars=limit(track().bars+d,1,128);
        if (k==2) track().quant=limit(track().quant+d,0,Rates);
        if (k==3) routeInput(track().input+d);
    }
    void advanceStep() {
        if (page!=Sequencer || setup || !recording || !stepRecording || !(recordMask&(1u<<active))) return;
        for(int k=0;k<Keys;++k) if (keyDown[k]) return;
        edit.cursor=edit.cursor+1<pattern().length ? edit.cursor+1 : 0;
        edit.tone=0;
    }
