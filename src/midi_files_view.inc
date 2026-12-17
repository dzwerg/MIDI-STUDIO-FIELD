    void midiOptions() {
        FileDesk& f=s->files;
        bool group=s->mode==Concert;
        label(10,49,group?"PROJECT MIDI EXPORT":"MIDI IMPORT",Mint);
        right(469,52,"<  SETUP  >",Dim,1);
        if (group) {
            label(10,95,f.format?"ONE TRACK PER PART":"MERGE TRACKS",White);
            label(10,139,"BARS APPLY TO PATTERNS AND MIX   /   8 PROJECT",Dim,1);
            knob(0,"BARS",f.bars);
            knob(1,"SMF TYPE",f.format);
        } else {
            label(10,95,f.filter?"ONE MIDI CHANNEL":"FIRST PART",White);
            label(10,139,"SHIFT + 8 FOR FILES    /    8 TO IMPORT A FULL PROJECT",Dim,1);
            knob(0,"CHANNEL",f.filter,f.filter?0:"ALL");
        }
    }
    const char* fileHint() {
        FileDesk& f=s->files;
        int op=f.op;
        if (op==ExportSong) return f.kind==SeqFile?"ONE COMPLETE PATTERN":"ONE TAKE WITH TRACK TRANSPOSE";
        if (op==ExportAll && f.kind==MidFile) return "ALL FOUR TAKES / SMF 1";
        if (op>=ExportAll) {
            b.start("SMF ").num(f.format);
            if (op!=ExportAll) b.add("   ").num(f.bars).add(" BARS");
            return b.add("   /   PERFORMANCE SETUP").data;
        }
        if (op==NewSong) return "NEW PROJECT IN MEMORY / KEEP FILES";
        if (op==EraseSong) return "DELETE FILE / KEEP MUSIC IN MEMORY";
        if (op==CopySong || op==NameSong) return "ENTER AN UNUSED NAME";
        if (f.kind==StudioFile && op==ImportSong) return "MIDI TO NEW PROJECT / UP TO FOUR PARTS";
        if (f.kind==StudioFile) return op==LoadSong?"RESTORE ALL FOUR TRACKS":"ALL FOUR TRACKS AND SETTINGS";
        if (f.type()==MidFile && f.fileSource()) {
            b.start(f.kind==SeqFile?"MIDI TO PATTERN":"MIDI TO TAKE");
            if (f.filter) b.add("  /  CH ").num(f.filter);
            else b.add("  /  FIRST PART");
            return b.data;
        }
        if (f.type()==SeqBank) return "ALL EIGHT PATTERNS ON THIS TRACK";
        if (f.type()==ChordBank) return "ALL EIGHT CHORDS ON THIS TRACK";
        if (f.kind==SeqFile) return b.start("PATTERN ").num(s->track().patterns.selected+1).data;
        if (f.kind==ChordFile) return b.start("CHORD ").num(s->track().chord.selected+1).data;
        if (f.kind==MidFile) return "CURRENT TAKE / ORIGINAL PITCHES";
        return f.kind==ArpFile?"CURRENT ARPEGGIATOR":"FOUR CONTROLLER ASSIGNMENTS AND VALUES";
    }
