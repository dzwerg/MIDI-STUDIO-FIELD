    void dialog(const char* question,const char* action) {
        box(0,62,480,110,Bg);
        box(9,73,462,90,Panel);
        box(9,73,4,90,Red);
        label(24,85,question,Red);
        label(24,112,action,White);
        label(24,140,"DRUM CANCEL",Dim);
    }
    const char* recordMode() const {
        static const char* const mode[]={"REPLACE","OVERDUB","LOOP","STEP"};
        return mode[s->track().recMode];
    }
    void liveSetupKnobs() {
        Track& t=s->track();
        knob(0,"CHANNEL",t.channel+1);
        knob(1,"VELOCITY",t.velocity,t.velocity?0:"TOUCH");
        knob(2,"TRANSPOSE",t.transpose);
        knob(3,"TEMPO",s->song.bpm);
    }
    void patternKnobs() {
        Pattern& p=s->pattern();
        knob(0,"LENGTH",p.length);
        knob(1,"RATE",0,division(p.rate));
        knob(2,"SWING %",p.swing);
        knob(3,"PATTERN",s->track().patterns.selected+1);
    }
    void timingKnobs() {
        Step& st=s->step();
        knob(0,"MICROTIMING %",st.micro);
        knob(1,"PROBABILITY %",st.chance);
        knob(2,"RATCHETS",st.repeat);
        knob(3,"TRANSPOSE",s->track().transpose);
    }
    void arpSetupKnobs() {
        Track& t=s->track();
        knob(0,"SWING %",t.arp.swing);
        knob(1,"TEMPO",s->song.bpm);
        knob(2,"TRANSPOSE",t.transpose);
        knob(3,"VELOCITY",t.velocity,t.velocity?0:"TOUCH");
    }
    void setupView() {
        Track& t=s->track();
        if (s->page==Live) {
            static const char* const modes[]={"POLY","MONO","DRUM"};
            label(10,73,"KEYBOARD",Mint);
            label(10,105,t.bus?"PORT B":"PORT A",Blue);
            label(142,105,modes[t.mode],Gold);
            label(261,105,t.route.local?"LOCAL ON":"LOCAL OFF",Gray);
            label(10,142,"CLICK BLUE PORT   OCHRE MODE   GRAY KEYS   RED BACK",Dim,1);
            liveSetupKnobs();
        } else if (s->page==Sequencer) {
            static const char* const pages[]={"PATTERN","STEP TIMING","STEP CC"};
            Step& st=s->step();
            for (int i=0;i<3;++i) {
                label(10+i*156,69,pages[i],s->section==i?White:Dim,1);
                box(9+i*156,81,151,2,s->section==i?Mint:Line);
            }
            b.start("PATTERN ").num(t.patterns.selected+1).add("  STEP ").num(s->edit.cursor+1);
            label(10,96,b.data,White);
            right(469,96,st.tie?"TIE ON":"TIE OFF",st.tie?Gold:Dim);
            if (!s->section) {
                patternKnobs();
                label(10,127,"ADJUST THE SELECTED PATTERN",Mint);
            } else if (s->section==1) {
                timingKnobs();
                label(10,127,"CLICK BLUE FOR TIE",Blue);
            } else {
                knob(0,"STEP",s->edit.cursor+1);
                knob(1,"CC NUMBER",st.cc);
                knob(2,"CC VALUE",st.value);
                knob(3,"GATE % / CC",st.gate?st.gate:t.gate);
                label(10,127,st.ccOn?"CC ON":"CC OFF",st.ccOn?Mint:Dim);
                label(137,127,"CLICK RED TO TOGGLE",Red);
            }
            label(10,156,"LIFT / DROP   CHANGE PAGE        DRUM   RETURN TO NOTES",Dim,1);
        } else if (s->page==Recorder) {
            label(10,72,recordMode(),Gold);
            right(470,72,t.route.inLink==1?"USB INPUT":t.route.inLink==2?"OS INPUT":"ALL INPUTS",Blue);
            const char* const info[]={"REPLACE ASKS BEFORE ERASING","ADD TO THE CURRENT TAKE",
                                    "RECORD REPEATING BARS","ENTER ONE STEP AT A TIME"};
            label(10,102,info[s->track().recMode]);
            label(10,141,"CLICK RED   INPUT SOURCE     /     DRUM   BACK",Dim,1);
            knob(0,"MODE",0,recordMode());
            knob(1,"LOOP BARS",s->track().bars);
            knob(2,"QUANTIZE",0,s->track().quant ? division(s->track().quant-1) : "FREE");
            inputKnob(3);
        } else if (s->page==Editor) {
            PianoRoll& r=s->roll;
            const char* const names[]={"MARK","CHORD","ALL","QUANTIZE","COPY","CUT","PASTE",
                                       r.automation?"NOTES":"CC VIEW","UNDO","REDO"};
            label(10,66,r.automation?"CC EDIT":"NOTE EDIT",Mint,1);
            label(125,66,b.start().num(r.selected).add(" SELECTED").data,Dim,1);
            right(468,66,"BLUE CHOOSE   RED CLICK RUN",Red,1);
            for (int i=0;i<10;++i) {
                int x=9+(i%5)*93, y=82+(i/5)*31;
                bool selected=s->section==i;
                box(x,y,90,27,selected?Blue:Panel);
                label(x+6,y+10,names[i],selected?Bg:White,1);
            }
            label(10,152,"CLICK   NOTES / CC      UNDO             REDO             APPLY",Dim,1);
            knob(0,"TOOL",0,names[s->section]);
            knob(1,"TRANSPOSE",0,r.automation?"--":noteName(r.pitch));
            knob(2,"GRID",0,division(r.grid));
            knob(3,"ZOOM STEPS / RUN",4<<r.zoom);
        } else if (s->page==Arp) {
            label(10,76,"ARPEGGIATOR TIMING",Mint);
            label(10,108,"TEMPO APPLIES TO ALL TRACKS");
            label(10,145,"CLICK RED OR DRUM TO RETURN",Dim,1);
            arpSetupKnobs();
        }
    }
