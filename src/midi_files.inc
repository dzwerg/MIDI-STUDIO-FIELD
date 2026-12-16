    void toggleMidiFiles() {
        files.confirm=midiFiles.confirm=false;
        if (midiFiles.visible) {
            midiFiles.visible=false;
            files.open(song);
            return;
        }
        if (running || recording) { toast("STOP FIRST"); return; }
        DiskWorkspace* w=workspace();
        if (!w) { toast("FILE MEMORY NOT READY"); return; }
        midiFiles.visible=true;
        midiFiles.scan(*w);
        message.n=0;
    }
    void fileAction(int k) {
        MidiDesk& m=midiFiles;
        if (k!=Click+3 || running || recording) m.confirm=false;
        if (running || recording) { toast("STOP FIRST"); return; }
        DiskWorkspace* mem=workspace();
        if (!mem) { m.confirm=false; toast("FILE MEMORY NOT READY"); return; }
        DiskWorkspace& w=*mem;
        if (k==Click) { m.scan(w); return; }
        if (k!=Click+3) return;
        if (!m.available || (m.mode==ImportMidi && !m.count)) { toast("NO MIDI FILE"); return; }
        const bool destructive=m.mode==ImportMidi && (m.filter ? track().take.count!=0 : dirty());
        if (destructive && (!m.confirm || due(now,m.until))) {
            m.confirm=true; m.until=now+2500;
            message.n=0; return;
        }
        m.confirm=false;
        if (m.mode!=ImportMidi) {
            const SmfResult result=m.save(w,song);
            Text written;
            written.start("EXPORTED ").add(m.target.data);
            m.scan(w);
            toast(result==MidiOk?written.data:smfResult(result));
            return;
        }
        SmfResult result=m.load(w,song.bpm);
        if (result!=MidiOk) { toast(smfResult(result)); return; }
        if (m.filter) {
            Track& t=track();
            roll.log.save(t.take,active,now);
            copyTake(t.take,w.staged.tracks[0].take);
            t.source=TakeOnly; song.engines|=TakeOnly; reseek(active);
        } else {
            if (!installProject(w.staged)) return;
            files.active=Slots;
        }
        saved.music=true;
        toast(w.reader.repaired?"IMPORTED / ENDS REPAIRED":m.filter?"TAKE IMPORTED":"MIDI IMPORTED / UNSAVED");
    }
