    void arpeggiator() {
        const ArpConfig& a=s->track().arp;
        const Performance& p=s->performance[s->active];
        label(10,48,a.hold?"HOLD":"KEYS",a.hold?Red:Dim);
        if (!p.length) {
            for (int i=0;i<16;++i) box(11+i*29,147,24,3,Raised);
        } else {
            // Give a triad as much space as a wide four-octave arpeggio.
            int low=127,high=0;
            for (int j=0;j<p.length;++j) {
                if (p.pitches[j]<low) low=p.pitches[j];
                if (p.pitches[j]>high) high=p.pitches[j];
            }
            int width=464/p.length;
            for (int j=0;j<p.length;++j) {
                int n=p.pitches[j],x=8+j*width;
                int h=high==low?50:16+(n-low)*53/(high-low);
                int gap=width>14?5:1;
                box(x,144-h,width-gap,h,p.sounding && p.note==n?Mint:color(j));
                if (width>=30) label(x+1,151,noteName(n),p.sounding && p.note==n?Mint:White,1);
            }
        }
        knob(0,"ORDER",0,arpName(a.order));
        knob(1,"RATE",0,division(a.rate));
        knob(2,"OCTAVES",a.octaves);
        knob(3,"GATE % / HOLD",a.gate);
    }
    void arpEdit() {
        Track& t=s->track();
        for (int i=0;i<16;++i) {
            int x=10+i*28+(i&1?28*t.arp.swing/100:0);
            box(x,70,10,60,i&1?Blue:Gray);
        }
        knob(0,"SWING %",t.arp.swing);
        knob(1,"BPM / RESTART",s->song.bpm);
        knob(2,"TRANSPOSE",t.transpose);
        knob(3,"VELOCITY",t.velocity,t.velocity?0:"TOUCH");
    }
    void chordMode() {
        ChordConfig& chord=s->track().chord;
        const Shape& shape=s->chords.learning?s->chords.draft:chord.current();
        int cur=s->chords.index<shape.count?s->chords.index:0;
        const bool learning=s->chords.learning;
        if (s->page==Chord) {
            int notes[Voices];
            shape.pitches(notes,shape.reference);
            for (int i=0;i<Banks;++i) {
                int x=8+i*58;
                box(x,43,54,18,i==chord.selected?Blue:Panel);
                label(x+23,48,b.start().num(i+1).data,i==chord.selected?Bg:Dim,1);
            }
            int width=464/shape.count;
            for (int i=0;i<shape.count;++i) {
                int pitch=notes[i];
                int x=8+i*width;
                int h=limit(pitch-20,5,72);
                box(x,144-h,width-4,h,Panel);
                box(x,144-h,width-4,4,color(i));
                label(x+2,150,pitch>=0 && pitch<=127?noteName(pitch):"--",White,width>=56?2:1);
            }
            knob(0,"CHORD",chord.selected+1);
            knob(1,"INVERSION",shape.inversion);
            knob(2,"OCTAVE",shape.octave);
            knob(3,"VELOCITY",shape.velocity,shape.velocity?0:"TOUCH");
            return;
        }
        if (learning) {
            label(10,68,"LEARN",Red);
            label(88,68,!shape.count?"1 PLAY ROOT":"2 ADD NOTES",Gold);
            if (shape.count) label(262,68,"3 RED SAVE",Mint);
        } else {
            label(10,68,s->harmonizes(s->active)?"ON":"OFF",s->harmonizes(s->active)?Mint:Dim);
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
            label(10,158,"INTERVALS FOLLOW THE FIRST NOTE    /    4 TO CANCEL",Dim,1);
            knob(0,"LEARN / LOCKED",0,"KEYS");
            knob(1,"ROOT / LOCKED",0,shape.count?noteName(shape.reference):"--");
            knob(2,"NOTES / LOCKED",shape.count);
            knob(3,"CLICK",0,shape.count?"STORE":"WAIT");
        } else {
            label(10,158,"CLICK   RESET           REMOVE VOICE     ADD VOICE       LEARN",Dim,1);
            knob(0,"SHAPE",chord.selected+1);
            knob(1,"VOICE",cur+1);
            knob(2,"SEMITONES",shape.offset[cur]);
            knob(3,"TRANSPOSE",shape.transpose);
        }
    }
