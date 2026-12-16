    void midiBrowser() {
        MidiDesk& m=s->midiFiles;
        bool read=m.mode==ImportMidi;
        label(10,69,read?"FROM":"TO",Blue);
        const char* name=read?m.selected():m.target.data;
        b.start();
        while (*name) { b.ch(printable(*name)?*name:'_'); ++name; }
        label(86,69,b.n?b.data:m.available?"NO .MID FILES":"DISK UNAVAILABLE",White,b.n>31?1:2);
        b.start("T").num(s->active+1).add(" / CH ").num(s->track().channel+1);
        if (read) label(10,99,m.filter?"REPLACE TAKE":"REPLACE RAM",Gold);
        else label(10,99,m.mode==ExportMix?"USE TRACK SOURCES":m.mode==ExportSequence?"SELECTED BANKS":"ONE PASS / TAKE",Gold);
        right(469,99,b.data,Gray);
        if (m.confirm) label(10,130,read?"IMPORT":"EXPORT",Red);
        else label(10,130,read?"ALL = NEW PROJECT   /   CH = CURRENT TAKE":"WRITE NEW FILE / KEEP EXISTING FILES",Dim,1);
        label(10,154,"LIFT/DROP  PROJECTS    BLUE CLICK  RESCAN    RED CLICK  RUN",Dim,1);
        b.start().num(m.count?m.index+1:0).ch('/').num(m.count);
        knob(0,"FILE",0,b.data);
        knob(1,"ACTION",0,midiTask(m.mode));
        if (read) knob(2,"CHANNEL",m.filter,m.filter?0:"ALL");
        else knob(2,"SMF TYPE",m.format);
        knob(3,"BARS / RUN",m.bars,m.mode<ExportSequence?"--":0);
        if (m.confirm) {
            b.start("RED IMPORT ").add(m.filter?"TO T":"ALL");
            if (m.filter) b.num(s->active+1);
            dialog(m.filter?"REPLACE CURRENT TAKE?":"DISCARD UNSAVED CHANGES?",b.data);
        }
    }
