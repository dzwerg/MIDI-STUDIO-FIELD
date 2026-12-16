    bool inputReady() {
        return (track().route.inLink!=2 && inputAvailable) ||
               (track().route.inLink!=1 && osAvailable);
    }
    void updateProtection() {
        out.protect=false;
        for (unsigned i=0;i<Tracks;++i) if (song.tracks[i].route.thru) out.protect=true;
        if (!out.protect) { clear(out.echo); clear(out.second.echo); }
    }
    void routeInput(int v) {
        if (recording) { toast("FINISH REC FIRST"); return; }
        router.thru[active].release(out);
        if (track().arp.enabled || track().chord.enabled) resetGenerators(active);
        track().input=limit(v,0,Disabled);
    }
    void routeChannel(int v) {
        int ch=limit(v,0,15);
        if (ch==track().channel) return;
        releaseControls(active);
        router.thru[active].release(out);
        if (track().arp.enabled || track().chord.enabled) resetGenerators(active);
        // Local and sequenced notes carry their original output address.
        if (players[active].pedals || players[active].bends) players[active].end(out);
        track().channel=ch;
    }
    void routeThru(bool value) {
        if (value && !inputReady()) { toast("NO MIDI INPUT"); return; }
        router.thru[active].release(out);
        if (track().arp.enabled || track().chord.enabled) resetGenerators(active);
        track().route.thru=value;
        updateProtection();
    }
    void routePort(bool field) {
        if (out.field==field) return;
        if (running || recording) { toast("STOP FIRST"); return; }
        if (field && !fieldReady()) { toast("NO FIELD ROUTER"); return; }
        silence();
        out.flush();
        if (out.queued()) { toast("WAIT FOR RELEASE"); return; }
        out.online=out.second.online=false;
        out.field=field;
        song.port=field;
        out.poll(true);
        out.recover();
        clear(out.echo);
        toast(field?"FIELD / NOTES ONLY":"USB / FULL MIDI");
    }
    void incoming(u8 status,u8 a,u8 b,u8 origin=0) {
        origin=origin?1:0;
        router.lastSource=origin;
        ++router.received;
        router.last=packet(status,a,b); router.lastAt=now;
        if (status>=0xf8) { realtime(status); return; }
        u8 type=status&0xf0,channel=status&15;
        if (type<0x80 || type>=0xf0 || a>127 || b>127) return;
        if (type==0x90 && !b) type=0x80;
        if (type==0xc0 || type==0xd0) b=0;
        if (out.echoed(packet(type|channel,a,b),now)) {
            ++router.suppressed;
            return;
        }
        if (router.learn && page==Routing && (!track().route.inLink || track().route.inLink==origin+1)) {
            if (router.learn==5) {
                routeInput(channel); router.learn=0; toast("CHANNEL LEARNED");
            } else if (type==0xb0 && a<120) {
                const int slot=router.learn-1;
                Route& route=track().route;
                for (int j=0;j<4;++j) if (route.source[j]==a) route.source[j]=128;
                route.source[slot]=a;
                router.map=slot; router.learn=0; toast("CC LEARNED");
            }
        }
        for (unsigned i=0;i<Tracks;++i) {
            Track& t=song.tracks[i];
            if (t.route.inLink && t.route.inLink!=origin+1) continue;
            if (t.input!=Omni && t.input!=channel) continue;
            u8 key=a;
            if (type==0xb0 && a<120) {
                for (int j=0;j<4;++j) if (t.route.source[j]==a) {
                    key=t.cc[j]; t.value[j]=b; break;
                }
            }
            if (t.route.thru && audible(i) && (t.arp.enabled || t.chord.enabled)) {
                if (type==0x80 || type==0x90) {
                    incomingRoot(i,channel+16*origin,type,key,b);
                    continue;
                }
                if (type==0xb0 && (key==120 || key==123)) resetGenerators(i);
            }
            record(i,type,key,b);
            if (t.route.thru && audible(i)) router.thru[i].forward(out,t,channel+16*origin,type,key,b);
        }
    }
    void routeBus(bool secondary) {
        Track& t=track();
        if (t.bus==secondary) return;
        router.thru[active].release(out);
        if (t.arp.enabled || t.chord.enabled) resetGenerators(active);
        releaseControls(active);
        players[active].end(out);
        lanes[active].release(out);
        t.bus=secondary;
    }
    void routeTurn(int k,int d) {
        Track& t=track();
        Route& r=t.route;
        router.learn=0;
        if (router.tab==Channels) {
            if (k==0) routeInput(t.input+d);
            if (k==1) routeChannel(t.channel+d);
            if (k==2) routeThru(d>0);
            if (k==3) {
                const u32 before=audibleMask();
                t.enabled=d>0;
                updateAudible(before);
            }
        } else if (router.tab==Controllers) {
            if (k==0) router.map=limit(router.map+d,0,3);
            int i=router.map;
            if (k==1) {
                int next=limit(int(r.source[i])+d,0,128);
                if (next>=120) next=d>0?128:119;
                for (int j=0;j<4;++j) if (r.source[j]==next) r.source[j]=128;
                r.source[i]=next;
            }
            if (k==2) t.cc[i]=limit(t.cc[i]+d,0,119);
            if (k==3) liveTurn(i,d,false,0);
        } else if (router.tab==Keyboard) {
            if (k==0) r.local=d>0;
            if (k==1) r.layer=d>0;
            if (k==2) r.low=limit(r.low+d,0,r.high);
            if (k==3) r.high=limit(r.high+d,r.low,Keys-1);
        } else {
            if (k==0) routePort(d>0);
            if (k==1) routeBus(d>0);
            if (k==2) {
                if (running) { toast("STOP FIRST"); return; }
                song.sync=limit(song.sync+d,1,3);
                out.sync=song.sync;
            }
        }
    }
    void cycleInput() {
        router.thru[active].release(out);
        if (track().arp.enabled || track().chord.enabled) resetGenerators(active);
        router.learn=0;
        Route& r=track().route;
        r.inLink=(r.inLink+1)%3;
        toast(!r.inLink?"INPUT / ALL":r.inLink==1?"INPUT / USB":"INPUT / OS");
    }
    void routeAction(int k) {
        if (k==Lift || k==Drop) {
            router.tab=(router.tab+(k==Lift?3:1))&3;
            router.learn=0;
            return;
        }
        if (k<Click || k>=Click+4) return;
        if (router.tab==Channels) {
            if (k==Click) {
                if (recording || !inputReady()) { toast("INPUT NOT READY"); return; }
                router.learn=router.learn?0:5;
            }
            if (k==Click+1) {
                if (recording) { toast("FINISH REC FIRST"); return; }
                cycleInput();
            }
            if (k==Click+2) routeThru(!track().route.thru);
            if (k==Click+3) routeTurn(3,track().enabled?-1:1);
        } else if (router.tab==Controllers) {
            if (!inputReady()) { toast("NO MIDI INPUT"); return; }
            router.map=k-Click;
            router.learn=router.learn==router.map+1 ? 0 : router.map+1;
        } else if (router.tab==Keyboard) {
            if (k==Click) track().route.local^=1;
            if (k==Click+1) track().route.layer^=1;
        } else {
            if (k==Click) routePort(!out.field);
            if (k==Click+1) routeTurn(1,track().bus?-1:1);
            if (k==Click+2) routeTurn(2,song.sync==3?-2:1);
            if (k==Click+3) router.received=out.sent=out.second.sent=router.suppressed=0;
        }
    }
