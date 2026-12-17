// Only the visible frame dispatches browser input. Never touch card storage
// while recording, playing, in disk mode or from an audio/input callback.
    void projectView() {
        if (page!=Projects || !files.refresh || running || recording || dj.paused) return;
        DiskWorkspace* w=workspace();
        if (!w) { files.available=files.confirm=false; return; }
        files.scan(active,song,*w);
    }
    void projectTurn(int k,int d) {
        projectView();
        files.turn(k,d);
        projectView();
    }
    bool installProject(Project& next) {
        if (next.port && !fieldReady()) { toast("OS PORT UNAVAILABLE"); return false; }
        if (next.port!=out.field) routePort(next.port);
        else { silence(); out.flush(); }
        if (next.port!=out.field || out.queued()) { toast("WAIT FOR RELEASE"); return false; }
        song=next;
        saved.remember(song);
        out.sync=song.sync;
        clear(out.second.echo);
        hasPosition=false; clock.rewind(now); clear(lanes); clear(players); clear(edit);
        clear(capture); clear(router.thru); clear(out.echo);
        router.learn=router.map=0; recordMask=0; confirmClear=0;
        roll.init(); clear(steps); clear(takeTime); for (u8& z:takeZoom) z=2; for (u8& g:takeGrid) g=4; clear(chords); preview.rewind(now); active=0;
        updateProtection();
        clear(files.saved);
        if (returnPage==Editor && musicalRoll()) openRoll();
        return true;
    }
    void loadPart(int kind,Track& source) {
        Track& t=track();
        if (kind==SeqFile || kind==SeqBank) {
            releasePlayback(active,PatternOnly);
            if (kind==SeqBank) {
                for (int j=0;j<Banks;++j) {
                    int id=Banks*active+j;
                    for (int n=0;n<History;++n)
                        if (edit.history.owner[n]==id) edit.history.owner[n]=255;
                }
            } else snapshot();
        }
        if (kind==ChordFile || kind==ChordBank || kind==ArpFile) {
            resetGenerators(active);
            router.thru[active].release(out);
        }
        if (kind==ControlFile) releaseControls(active);
        ObjectCodec::apply(kind,source,t);
        if (kind==SeqBank || kind==ChordBank) files.saved.bank(kind,active);
        if (kind==SeqFile || kind==SeqBank) {
            edit.cursor=limit(edit.cursor,0,pattern().length-1);
            edit.tone=0; steps[active]=edit.cursor;
            lanes[active].rewind(pattern()); hasPosition=false;
            if (returnPage==Editor) openRoll();
        }
        saved.music=true;
    }
    const char* nativeRead(DiskWorkspace& w,int kind,int n) {
        if (kind==StudioFile || kind==LegacyFile) {
            if (n<HeaderSize || getLE(w.data+16)>=Slots) return "PROTECTED FILE";
            FileState state=w.decode(n,getLE(w.data+16));
            if (state==Future) return "NEW FORMAT";
            return state==Valid?0:state==Damaged?"DAMAGED FILE":"PROTECTED FILE";
        }
        if (kind==MidFile) {
            SmfResult result=w.reader.read(w.data,n,w.staged);
            return result==MidiOk || result==Complex?0:"PROTECTED MIDI FILE";
        }
        return ObjectCodec::decode(w,kind,n)?0:"INVALID PRESET";
    }
    void query(const char* question,const FileTransaction& tx,unsigned loss=0) {
        FileDesk& f=files;
        f.confirm=true; f.expected=tx.old; f.confirmed=tx.name;
        f.question.start(question); message.n=0; f.lossPrompt=loss!=0;
        if (loss) describeLoss(loss);
        else f.details.start(tx.name.data);
    }
    const char* recoverLegacy(DiskWorkspace& w,FileTransaction& tx,bool approved,const char* original) {
        const char* name=tx.name.data;
        if (tx.name.n!=10 || name[3]<'0' || name[3]>'1' || name[4]<'0' || name[4]>'9') return original;
        int i=(name[3]-'0')*10+name[4]-'0'-1;
        if (i<0 || i>=Slots) return original;
        ProjectSlot slot;
        slot.scan(w,i);
        Text good,bad;
        slot.filename(good,slot.winner);
        slot.filename(bad,1-slot.winner);
        if (!sameName(bad.data,name) || !slot.used() || slot.side[1-slot.winner].state!=Damaged)
            return original;
        FileDesk& f=files;
        if (!approved) {
            query(dirty()?"DISCARD CHANGES AND RECOVER?":"RECOVER OTHER COPY?",tx);
            f.details.start("LOAD ").add(good.data);
            f.recoveryCRC=slot.newest().crc; f.recoverySerial=slot.newest().serial;
            return 0;
        }
        if (slot.newest().crc!=f.recoveryCRC || slot.newest().serial!=f.recoverySerial ||
            !slot.fetch(w)) return "FILE CHANGED / RETRY";
        if (!installProject(w.staged)) return 0;
        saved.music=true;
        return "RECOVERED COPY / SAVE AS PRJ";
    }
    const char* receiveFile(DiskWorkspace& w,FileTransaction& tx,bool approved) {
        FileDesk& f=files;
        const int kind=f.type();
        int part=0; unsigned loss=0;
        const char* error=kind==MidFile ? readMusic(w,tx.old.bytes,part,loss) : nativeRead(w,kind,tx.old.bytes);
        if (error && kind==LegacyFile) return recoverLegacy(w,tx,approved,error);
        if (error) return error;
        const bool project=f.kind==StudioFile;
        int dest=project?int(StudioFile):kind==MidFile?int(f.kind):kind;
        const char* ask=0;
        if (project && dirty()) ask="DISCARD UNSAVED CHANGES?";
        else if (dest==SeqFile && populated(pattern())) ask="REPLACE CURRENT PATTERN?";
        else if (dest==SeqBank) ask="REPLACE ALL 8 PATTERNS?";
        else if (dest==MidFile && track().take.count) ask="REPLACE CURRENT TAKE?";
        else if (dest==ChordBank) ask="REPLACE ALL 8 CHORDS?";
        else if (dest==ChordFile) ask="REPLACE CURRENT CHORD?";
        else if (dest==ArpFile || dest==ControlFile) ask="REPLACE CURRENT PRESET?";
        if (!approved && (ask || loss)) {
            query(ask?ask:"IMPORT WITH CHANGES?",tx,loss);
            return 0;
        }
        if (project) {
            if (kind==StudioFile) projectTitle(w.staged.name,tx.name.data);
            if (!installProject(w.staged)) return 0;
            if (kind==StudioFile) f.saved.project=tx.name;
            else saved.music=true; // Legacy files stay read-only.
            return kind==LegacyFile?"OLD PROJECT / SAVE AS PRJ":
                   kind==MidFile?"MIDI IMPORTED / UNSAVED":"PROJECT LOADED";
        }
        if (dest==MidFile) applyTake(w.staged.tracks[part].take);
        else loadPart(dest,w.staged.tracks[0]);
        if (kind==dest && (kind!=MidFile || (!loss && !f.filter && sameName(tx.name.data+tx.name.n-4,".mid"))))
            f.saved.current(dest,active,track())=tx.name;
        else f.saved.current(dest,active,track()).start();
        return dest==MidFile?"TAKE LOADED":kind==MidFile?"PATTERN IMPORTED":"LOADED";
    }
    const char* organize(DiskWorkspace& w,FileTransaction& tx,bool approved) {
        FileDesk& f=files;
        if (f.type()==LegacyFile) return "LEGACY / LOAD ONLY";
        const char* error=nativeRead(w,f.type(),tx.old.bytes);
        if (error) return error;
        if (f.op!=EraseSong && !f.target.n) return "ENTER A NAME";
        if (!approved && f.op!=CopySong) {
            query(f.op==EraseSong?"DELETE THIS FILE?":"RENAME THIS FILE?",tx);
            return 0;
        }
        if (f.op==EraseSong) {
            error=tx.erase(w);
            if (error) return error;
            if (sameName(tx.name.data,f.saved.project.data)) saved.music=true;
            f.saved.relink(tx.name.data,"");
            return "DELETED / RAM RETAINED";
        }
        error=tx.duplicate(w,f.target.data,f.op==NameSong);
        if (error) return error;
        if (f.op==NameSong) {
            if (sameName(tx.name.data,f.saved.project.data)) projectTitle(song.name,f.target.data);
            f.saved.relink(tx.name.data,f.target.data);
        }
        f.focus=f.target;
        return f.op==NameSong?"RENAMED":"COPY VERIFIED";
    }
    const char* storeFile(DiskWorkspace& w,FileTransaction& tx,bool approved) {
        FileDesk& f=files;
        const int kind=f.type();
        const char* error=0;
        u32 generation=1;
        if (!tx.old.missing()) {
            if (f.op>=ExportSong) return "NAME IN USE";
            error=nativeRead(w,kind,tx.old.bytes);
            if (error) return error;
            if (!approved) {
                query(kind==StudioFile?"OVERWRITE SAVED PROJECT?":"OVERWRITE THIS FILE?",tx);
                return 0;
            }
            if (kind==StudioFile) {
                generation=getLE(w.data+12)+1;
                if (!generation) ++generation;
            }
        }
        // Validate and render first. Do not leave a backup if no music or
        // invalid data makes a save impossible. Encoding uses the scratch
        // buffer again after the safety copy has been checked.
        char title[13];
        projectTitle(title,tx.name.data);
        u32 n=0;
        for (int pass=0;pass<2;++pass) {
            if (kind==StudioFile) n=w.encode(song,title,0,generation);
            else if (kind==MidFile) error=writeMusic(w,n);
            else n=ObjectCodec::encode(w,kind,track());
            if (error || !n) return error?error:"INVALID DATA";
            if (pass || tx.old.missing()) break;
            error=tx.protect(w);
            if (error) return error;
        }
        error=tx.replace(w,n);
        if (error) return error;
        f.focus=tx.name;
        if (f.op>=ExportSong) {
            Text report; toast(report.start("EXPORTED ").add(tx.name.data).data);
            return 0;
        }
        f.saved.current(kind,active,track())=tx.name;
        if (kind==StudioFile) { copyName(song.name,title); saved.remember(song); }
        return "SAVE VERIFIED";
    }
    void projectAction(int k) {
        if (k!=Click+3) return;
        FileDesk& f=files;
        const bool approved=f.confirm;
        f.confirm=false;
        if (running || recording || dj.paused) { toast("STOP FIRST"); return; }
        DiskWorkspace* mem=workspace();
        if (!mem) { toast("FILE MEMORY NOT READY"); return; }
        DiskWorkspace& w=*mem;
        if (f.op==NewSong) {
            if (!approved && dirty()) {
                f.question.start("DISCARD UNSAVED CHANGES?");
                f.lossPrompt=false; f.details.start("NEW PROJECT"); f.confirm=true; message.n=0; return;
            }
            w.staged.init();
            if (installProject(w.staged)) { enter(Live); toast("NEW CONTROLLER"); }
            return;
        }
        projectView();
        if (!f.available) { f.refresh=true; toast("DIRECTORY UNAVAILABLE"); return; }
        if (f.fileSource() && !f.count) { toast("NO MATCHING FILES"); return; }
        const char* name=f.fileSource()?f.selected():f.target.data;
        if (!*name) { toast("ENTER A NAME"); return; }
        FileTransaction tx;
        const char* result=tx.inspect(w,name,f.fileSource());
        if (!result && approved && (!f.expected.same(tx.old) || !sameName(f.confirmed.data,tx.name.data)))
            result="FILE CHANGED / RETRY";
        if (!result) {
            if (f.op==LoadSong || f.op==ImportSong) result=receiveFile(w,tx,approved);
            else if (f.fileSource()) result=organize(w,tx,approved);
            else result=storeFile(w,tx,approved);
        }
        if (!f.confirm) {
            if (result) toast(result);
            f.refresh=true;
            f.resetDraft=!result || f.op==NameSong || f.op==CopySong || f.op>=ExportSong;
        }
    }
