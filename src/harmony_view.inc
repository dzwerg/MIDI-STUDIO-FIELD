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
        label(10,68,s->chords.learning?"LEARN":chord.enabled?"ON":"OFF",chord.enabled?Mint:Gold);
        label(100,68,s->chords.learning?"PLAY ROOT, THEN INTERVALS":"INTERVALS FROM ROOT",White);
        b.start().num(shape.count).add("/16");
        right(469,68,b.data,Gray);
        for (int i=0;i<Voices;++i) {
            int x=9+(i&7)*58,y=92+(i>>3)*31;
            bool lit=i==cur && i<shape.count && !s->chords.learning;
            box(x,y,55,28,lit?color(s->active):Panel);
            if (i<shape.count) {
                b.start(shape.offset[i]>0?"+":"").num(shape.offset[i]);
                label(x+7,y+7,b.data,lit?Bg:White);
            }
        }
        label(10,158,s->chords.learning?"CLICK RED  STORE SHAPE      CUT  CANCEL":
              "CLICK  ON/OFF   REMOVE   ADD   LEARN      LIFT/DROP  COPY/PASTE",Dim,1);
        knob(0,"SHAPE",chord.selected+1);
        knob(1,"VOICE",cur+1);
        knob(2,"SEMITONES",shape.count?shape.offset[cur]:0);
        knob(3,"TRANSPOSE",s->track().transpose);
    }
