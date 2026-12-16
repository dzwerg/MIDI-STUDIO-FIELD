    void arpeggiator() {
        const ArpConfig& a=s->track().arp;
        const Performance& p=s->performance[s->active];
        label(10,66,a.enabled?"ON":"OFF",a.enabled?Mint:Red);
        label(70,66,a.hold?"HOLD":"KEYS",a.hold?Gold:Dim);
        b.start("SW ").num(a.swing).ch('%');
        label(152,66,b.data,White);
        b.start("NOTES ").num(p.length);
        label(260,66,b.data,Dim);
        b.start().num(p.note);
        right(469,66,p.sounding?b.data:"--",Mint);
        for (int n=0;n<128;++n) {
            int h=p.length && p.velocity[n]?9+(p.velocity[n]*47)/127:2;
            int x=48+n*3;
            box(x,150-h,2,h,p.sounding && p.note==n?White:p.length && p.velocity[n]?color(s->active):Raised);
            if (!(n%12)) box(x,151,2,3,Line);
        }
        label(10,160,"BLUE ON/OFF   OCHRE RESTART   GRAY ORDER   RED HOLD   SYNTH SETUP",Dim,1);
        if (shift) { arpSetupKnobs(); return; }
        knob(0,"ORDER",0,arpName(a.order));
        knob(1,"RATE",0,division(a.rate));
        knob(2,"OCTAVES",a.octaves);
        knob(3,"GATE %",a.gate);
    }
    void chordMode() {
        ChordConfig& chord=s->track().chord;
        const Shape& shape=s->chords.learning?s->chords.draft:chord.current();
        int cur=s->chords.index<shape.count?s->chords.index:0;
        const bool learning=s->chords.learning;
        if (learning) {
            label(10,68,"LEARN",Red);
            label(88,68,!shape.count?"1 PLAY ROOT":"2 ADD NOTES",Gold);
            if (shape.count) label(262,68,"3 RED SAVE",Mint);
        } else {
            label(10,68,chord.enabled?"ON":"OFF",chord.enabled?Mint:Dim);
            label(82,68,b.start("SHAPE ").num(chord.selected+1).data,Blue);
            label(227,68,"RED LEARN",Red);
        }
        right(469,68,b.start().num(shape.count).add("/16").data,Gray);
        for (int i=0;i<Voices;++i) {
            int x=9+(i&7)*58,y=88+(i>>3)*33;
            bool lit=i==cur && i<shape.count && !learning;
            box(x,y,55,31,lit?Gold:Panel);
            if (i<shape.count) {
                int pitch=shape.reference+shape.offset[i];
                label(x+4,y+3,pitch>=0 && pitch<=127?noteName(pitch):"--",lit?Bg:White);
                b.start(shape.offset[i]>0?"+":"").num(shape.offset[i]);
                label(x+5,y+21,i?b.data:"ROOT",lit?Bg:Dim,1);
            }
        }
        if (learning) {
            label(10,158,"NOTES ARE STORED RELATIVE TO THE FIRST KEY    /    DRUM CANCEL",Dim,1);
            knob(0,"LEARN / LOCKED",0,"KEYS");
            knob(1,"ROOT / LOCKED",0,shape.count?noteName(shape.reference):"--");
            knob(2,"NOTES / LOCKED",shape.count);
            knob(3,"CLICK",0,shape.count?"STORE":"WAIT");
        } else {
            label(10,158,"CLICK   ON/OFF          REMOVE VOICE     ADD VOICE       LEARN",Dim,1);
            knob(0,"SHAPE",chord.selected+1);
            knob(1,"VOICE",cur+1);
            knob(2,"SEMITONES",shape.offset[cur]);
            knob(3,"TRANSPOSE",s->track().transpose);
        }
    }
