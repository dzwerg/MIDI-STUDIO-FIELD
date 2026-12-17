// Member functions of Studio. SMF input is staged and checked before any
// change to the live take, bank, MIDI routes or playback sources.
    int midiSetup() const {
        return mode==Sequencer?7:mode==Recorder?5:mode==Concert?4:-1;
    }
    void midiOptions(int k,int d) {
        if (mode==Concert) {
            if (k==0) files.bars=limit(files.bars+d,1,128);
            if (k==1) files.format=limit(files.format+d,0,1);
        } else if (k==0) files.filter=limit(files.filter+d,0,16);
    }
    const char* readMusic(DiskWorkspace& w,int n,int& part,unsigned& loss) {
        const bool whole=files.kind==StudioFile;
        MidiReader& r=w.reader;
        SmfResult result=r.read(w.data,n,w.staged,whole?0:files.filter,whole?0:song.bpm);
        if (result!=MidiOk) return smfResult(result);
        if (r.ignored || r.repaired || r.tempo.count>1) loss|=OtherLoss;
        if (whole) { projectTitle(w.staged.name,files.selected()); return 0; }
        if (r.parts>1) loss|=PartLoss;
        for (part=0;part<Tracks && !w.staged.tracks[part].take.count;++part) {}
        if (part==Tracks) return "NO CHANNEL DATA";
        if (files.kind==SeqFile) {
            const Take& take=w.staged.tracks[part].take;
            if (!PatternImport::convert(take,w.staged.tracks[0].patterns.current(),pattern().rate,loss))
                return "NO USABLE STEPS";
        }
        return 0;
    }
    void describeLoss(unsigned loss) {
        Text& info=files.details;
        info.start("LOSS");
        if (loss&PartLoss) info.add(" PARTS");
        if (loss&LengthLoss) info.add(" LENGTH");
        if (loss&TimingLoss) info.add(" TIME");
        if (loss&VoiceLoss) info.add(" NOTES");
        if (loss&CcLoss) info.add(" CC");
        if (loss&OtherLoss) info.add(" MIDI");
    }
    const char* writeMusic(DiskWorkspace& w,u32& n) {
        Project& dst=w.staged;
        int format=0;
        dst.init();
        if (files.op==SaveSong || files.op==SaveAs) {
            if (!track().take.count) return "EMPTY TAKE";
            // Store original pitches. EXPORT renders the track transpose.
            dst.bpm=song.bpm; dst.tracks[active].channel=track().channel;
            copyTake(dst.tracks[active].take,track().take);
        } else {
            const bool single=files.op==ExportSong;
            int render=files.op==ExportPerformance?ExportMix:
                files.op==ExportPatterns || files.kind==SeqFile?ExportSequence:ExportTakes;
            SmfResult result=w.renderer.render(song,dst,render,files.bars,single?int(active):-1);
            if (result!=MidiOk) return smfResult(result);
            if (!single) format=files.kind==MidFile?1:files.format;
        }
        projectTitle(dst.name,files.target.data);
        n=w.writer.write(dst,w.data,MaxFile,format);
        return n?0:"MIDI TOO LARGE";
    }
    void applyTake(const Take& from) {
        Track& t=track();
        releasePlayback(active,TakeOnly);
        roll.log.save(t.take,active,now);
        copyTake(t.take,from);
        takeTime[active]=minU(takeTime[active],t.take.duration);
        players[active].rewind(t.take);
        hasPosition=false;
        if (returnPage==Editor) openRoll();
        saved.music=true;
    }
