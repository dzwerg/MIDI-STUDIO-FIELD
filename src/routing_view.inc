    void inputKnob(int i) {
        u8 ch=s->track().input;
        knob(i,s->inputReady()?"INPUT CH":"IN CH / OFFLINE",ch+1,ch==Omni?"OMNI":ch==Disabled?"OFF":0);
    }
    void midiLine(int y,const char* name,u32 word,u32 count,u32 stamp) {
        const u8 status=word>>8;
        const char* const types[]={"OFF","ON","POLY","CC","PGM","AT","BEND","RT"};
        bool recent=count && s->now-stamp<150;
        box(10,y,6,14,recent?Mint:Line);
        label(22,y,name,Dim);
        if (!count) { label(76,y,"--",Line); return; }
        b.start(types[(status>>4)&7]);
        if (status<0xf0) b.add(" C").num(1+(status&15),2).ch(' ').num(u8(word>>16)).ch(' ').num(word>>24);
        else b.ch(' ').num(status);
        label(76,y,b.data,recent?Mint:White);
        b.start().num(count&0x7fffffffu);
        right(468,y,b.data,Dim);
    }
    void routing() {
        Track& t=s->track();
        Route& r=t.route;
        RoutingState& rt=s->router;
        const char* const tabs[]={"CHANNEL","CC MAP","KEYS","PORTS"};
        for (int i=0;i<4;++i) {
            int x=8+i*117;
            label(x+5,66,tabs[i],rt.tab==i?White:Dim,1);
            box(x,77,113,2,rt.tab==i?color(i):Line);
        }
        if (rt.tab==Channels) {
            label(10,94,r.inLink==1?"USB IN":r.inLink==2?"OS IN":"ALL IN",s->inputReady()?Blue:Red);
            label(165,94,r.thru?"THRU ON":"THRU OFF",r.thru?Mint:Dim);
            right(468,94,t.enabled?"OUT ON":"OUT OFF",t.enabled?Mint:Red);
            label(10,123,rt.learn?"PLAY MIDI TO LEARN CHANNEL":"CLICK  LEARN / SOURCE / THRU / OUTPUT",Gold,1);
            label(10,137,"TURN RED FOR PORT A OR B    /    LIFT FOR SYSTEM AND SYNC",Dim,1);
            inputKnob(0);
            knob(1,"OUTPUT CH",t.channel+1);
            knob(2,"THRU",0,r.thru?"ON":"OFF");
            knob(3,"PORT / OUTPUT",0,t.bus?"B HOST2":s->out.field?"OS NOTES":s->out.link==Host1?"A HOST1":"A USB");
        } else if (rt.tab==Controllers) {
            for (int i=0;i<4;++i) {
                int x=8+i*117;
                box(x,88,113,51,i==rt.map?Raised:Panel);
                b.start("CC ").num(t.cc[i]);
                label(x+6,115,b.data,color(i));
                b.start("IN ").num(r.source[i]);
                label(x+6,95,rt.learn==i+1?"LEARN":r.source[i]==128?"IN --":b.data,White);
            }
            int j=rt.map;
            knob(0,"SLOT",j+1);
            knob(1,"SOURCE CC",r.source[j],r.source[j]==128?"OFF":0);
            knob(2,"SEND CC",t.cc[j]);
            knob(3,"VALUE",t.value[j]);
        } else if (rt.tab==Keyboard) {
            for (int i=0;i<Tracks;++i) {
                const Route& lane=s->song.tracks[i].route;
                int y=86+i*16;
                b.start("T").num(i+1);
                label(10,y,b.data,color(i),1);
                for (int j=0;j<Keys;++j)
                    box(36+18*j,y,16,11,lane.plays(j,s->active==i)?color(i):Panel);
            }
            knob(0,"LOCAL",0,r.local?"ON":"OFF");
            knob(1,"LAYER",0,r.layer?"ON":"OFF");
            knob(2,"FIRST KEY",r.low+1);
            knob(3,"LAST KEY",r.high+1);
        } else {
            midiLine(89,rt.received?(rt.lastSource?"OS":"USB"):"IN",rt.last,rt.received,rt.lastAt);
            const Port& port=s->out.bus(t.address());
            midiLine(118,"OUT",port.last,port.sent,port.lastAt);
            knob(0,"SYSTEM",0,s->out.field?"OS NOTES":"USB");
            knob(1,port.online?"BUS / ON":"BUS / OFF",0,t.bus?"B HOST2":s->out.field?"A OS":s->out.link==Host1?"A HOST1":"A DEVICE");
            knob(2,"CLOCK + TRANS",0,s->song.sync==1?"A":s->song.sync==2?"B":"A + B");
            knob(3,"COUNTERS",0,"RESET");
        }
        label(10,157,rt.tab==Controllers?"LIFT/DROP  PAGE    CLICK A KNOB THEN SEND CC TO LEARN":
              rt.tab==Monitor?(s->out.field?"OS NOTES ONLY / NO CC, CLOCK OR BEND":
              b.start("LIFT/DROP PAGE  /  RX ").add(s->inputAvailable?(s->osAvailable?"USB+OS":"USB"):(s->osAvailable?"OS":"OFF")).add("  /  ECHO CUT ").num(rt.suppressed&0xfffff).data):
              "LIFT/DROP  PAGE    T1-T4  TRACK    SHIFT + STOP  PANIC",Dim,1);
    }
