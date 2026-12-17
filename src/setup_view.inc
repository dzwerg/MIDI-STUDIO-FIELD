    void dialog(const char* question,const char* action) {
        box(0,62,480,110,Bg);
        box(9,73,462,90,Panel);
        box(9,73,4,90,Red);
        label(24,85,question,Red);
        label(24,112,action,White);
        label(24,140,"STOP TO CANCEL",Dim);
    }
    const char* recordMode() const {
        static const char* const mode[]={"REPLACE","OVERDUB","LOOP","STEP"};
        return mode[s->track().recMode];
    }
    void keyboardEdit() {
        Track& t=s->track();
        const bool keyboard=s->section || s->mode==Concert;
        label(10,47,keyboard?"KEYBOARD":"CONTROLLER ASSIGNMENTS",White);
        if (s->mode==Live) right(470,51,keyboard?"<  CONTROLLERS":"KEYBOARD  >",Dim,1);
        if (!keyboard) {
            for (int i=0;i<4;++i) {
                fader(i,t.cc[i],73,87);
                Text tag; tag.start("CONTROL ").num(i+1);
                knob(i,tag.data,t.cc[i]);
            }
        } else {
            static const char* const modes[]={"POLY","MONO","DRUM"};
            for (int i=0;i<Keys;++i) {
                int x=10+i*19;
                bool active=t.route.plays(i,true);
                box(x,81,17,66,active?(s->keyDown[i]?Blue:White):Raised);
                if (i==7 || i==19) box(x+6,137,5,4,Line);
            }
            knob(0,"KEY MODE",0,modes[t.mode]);
            knob(1,"VELOCITY",t.velocity,t.velocity?0:"TOUCH");
            knob(2,"TRANSPOSE",t.transpose);
            knob(3,"OCTAVE",t.octave);
        }
    }
    void sourceSetup() {
        if (s->router.tab==s->midiSetup()) { midiOptions(); return; }
        Track& t=s->track();
        Step& st=s->step();
        Pattern& p=s->pattern();
        int page=s->router.tab;
        label(10,49,s->mode==Recorder?"RECORDING":page==4?"PATTERN":page==5?"STEP TIMING":"STEP CC + LENGTH",Mint);
        right(469,52,"<  SETUP  >",Dim,1);
        if (s->mode==Recorder) {
            label(10,99,"LOOP RECORDING",White);
            label(10,131,"RED CLICK CLEARS THIS TAKE AFTER CONFIRMATION",Dim,1);
            knob(0,"LOOP BARS",t.bars);
            knob(3,"CLICK",0,"CLEAR");
            return;
        }
        b.start("P").num(t.patterns.selected+1).add("    STEP ").num(s->edit.cursor+1);
        label(10,86,b.data);
        if (page==4) {
            label(10,139,"RED CLICK APPLIES THE SELECTED ACTION",Dim,1);
            knob(0,"LENGTH",p.length); knob(1,"RATE",0,division(p.rate));
            knob(2,"SWING %",p.swing); knob(3,"ACTION",0,s->menuAction?"CLEAR":"COPY NEXT");
        } else if (page==5) {
            label(10,137,st.tie?"TIE ON":"TIE OFF",st.tie?Gold:Dim,1);
            knob(0,"MICROTIMING %",st.micro); knob(1,"PROBABILITY %",st.chance);
            knob(2,"RATCHETS",st.repeat); knob(3,"TIE",0,st.tie?"ON":"OFF");
        } else {
            label(10,137,st.ccOn?"CC ON":"CC OFF",st.ccOn?Mint:Dim,1);
            right(469,137,"CLICK RED TO TOGGLE CC",Red,1);
            knob(0,"TRANSPOSE",t.transpose); knob(1,"CC NUMBER",st.cc); knob(2,"VALUE",st.value);
            unsigned len=s->edit.tone<st.count?st.tones[s->edit.tone].length:0;
            knob(3,"LENGTH TICKS",len,len?0:"GATE");
        }
    }
    void tools() {
        PianoRoll& r=s->roll;
        const char* const names[]={"CHORD",r.ranging?"END RANGE":"START RANGE","SELECT ALL","DESELECT",
                                    "QUANTIZE",r.automation?"NOTES":"CC EDIT","UNDO","REDO"};
        for (int j=0;j<ToolCount;++j) {
            int x=9+232*(j/4),y=45+30*(j%4);
            bool on=s->section==j;
            box(x,y,226,26,on?Blue:Panel);
            label(x+7,y+6,names[j],on?Bg:White);
        }
        knob(0,"TOOL",s->section+1);
        knob(1,"TRANSPOSE",0,r.automation?"--":noteName(r.pitch));
        knob(2,"GRID",0,division(r.grid)); knob(3,"ZOOM / APPLY",4<<r.zoom);
    }
