    void finishRecord() {
        if (!recording) return;
        for (int i=0;i<Tracks;++i) if (recordMask & (1u<<i)) {
            Take& take=song.tracks[i].take;
            if (song.recMode!=StepRecord) {
                capture[i].finish(take,positionOf(clock)-players[i].base);
                players[i].next=0;
                u32 pos=positionOf(clock)-players[i].base;
                while (players[i].next<take.count && take.points[players[i].next].time<=pos)
                    ++players[i].next;
            }
        }
        recordMask=0;
        recording=false;
        toast("TAKE CLOSED");
    }
    void recordButton(bool dub) {
        if (recording) { finishRecord(); return; }
        u32 mask=0;
        for (int i=0;i<Tracks;++i) if (song.tracks[i].arm) mask|=1u<<i;
        if (!mask) { toast("ARM A TRACK / GRAY + T"); return; }
        if (dub) song.recMode=Overdub;
        if (song.recMode==StepRecord) {
            enter(Sequencer);
            edit.through=false;
        } else {
            const unsigned length=song.bars*Bar;
            if (song.recMode==Loop) {
                for (int i=0;i<Tracks;++i) if (mask & (1u<<i)) {
                    const Take& take=song.tracks[i].take;
                    if (take.count && take.points[take.count-1].time>length) {
                        toast("LOOP TOO SHORT"); return;
                    }
                }
            }
            for (int i=0;i<Tracks;++i) if (mask & (1u<<i)) {
                Take& take=song.tracks[i].take;
                players[i].end(out);
                capture[i].begin();
                if (song.recMode==Replace) { take.reset(); players[i].rewind(); }
                take.loop=song.recMode==Loop;
                if (take.loop) {
                    take.duration=length;
                    if (running) players[i].base=positionOf(clock)-modulo(positionOf(clock),length);
                } else players[i].base=0;
            }
            if (!running) start(false);
        }
        recording=true;
        recordMask=mask;
        toast("RECORDING");
    }
    void record(unsigned i,u8 type,u8 a,u8 b) {
        if (!recording || !(recordMask&(1u<<i)) || song.recMode==StepRecord) return;
        Take& take=song.tracks[i].take;
        u32 at=positionOf(clock)-players[i].base;
        if (at>=LastTime) { finishRecord(); toast("TIME LIMIT"); return; }
        Point point={at,type,a,b,1};
        if (capture[i].write(take,point,song.quant)) {
            if (capture[i].lastIndex<players[i].next) ++players[i].next;
        } else if (capture[i].full) {
            finishRecord();
            toast("TAKE FULL");
        }
    }
    void incoming(u8 status,u8 a,u8 b) {
        if (status>=0xf8) { realtime(status); return; }
        u8 type=status&0xf0;
        if (type<0x80 || type>=0xf0 || a>127 || b>127) return;
        if (type==0x90 && !b) type=0x80;
        if (type==0xc0 || type==0xd0) b=0;
        for (unsigned i=0;i<Tracks;++i) {
            Track& t=song.tracks[i];
            if (t.input!=(status&15)) continue;
            record(i,type,a,b);
        }
    }
    void recTurn(int k,int d) {
        if (recording) { toast("FINISH REC FIRST"); return; }
        if (k==0) song.recMode=limit(song.recMode+d,0,StepRecord);
        if (k==1) song.bars=limit(song.bars+d,1,128);
        if (k==2) song.quant=limit(song.quant+d,0,Rates);
        if (k==3) track().input=limit(track().input+d,0,15);
    }
    void advanceStep() {
        if (!recording || song.recMode!=StepRecord || !(recordMask&(1u<<active))) return;
        for(int k=0;k<Keys;++k) if (keyDown[k]) return;
        edit.cursor=edit.cursor+1<pattern().length ? edit.cursor+1 : 0;
        edit.tone=0;
    }
