    void projectView() {
        if (page!=Projects) return;
        if (midiFiles.visible) {
            if (midiFiles.confirm && due(now,midiFiles.until)) midiFiles.confirm=false;
        } else files.preview(now,running);
    }
    void projectTurn(int k,int d) {
        u8 before=files.slot;
        files.turn(k,d);
        if (before!=files.slot) {
            files.refresh=true;
            files.refreshAt=now+120;
        }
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
        roll.init(); clear(steps); clear(chords); preview.rewind(now); active=0;
        updateProtection();
        copyName(files.draft,song.name);
        return true;
    }
    void projectAction(int k) {
        FileDesk& f=files;
        if (k!=Click+3) f.confirm=false;
        if (k==Click) {
            if (!f.refresh && f.info.used()) copyName(f.draft,f.info.newest().title);
            else copyName(f.draft,song.name);
            return;
        }
        if (k==Click+1) { copyName(f.draft,song.name); return; }
        if (k==Click+2) { f.position=(f.position+1)%12; return; }
        if (k!=Click+3) return;
        if (running || recording) { f.confirm=false; toast("STOP FIRST"); return; }
        DiskWorkspace* mem=workspace();
        if (!mem) { f.confirm=false; toast("FILE MEMORY NOT READY"); return; }
        DiskWorkspace& w=*mem;
        if (f.refresh) { f.refreshAt=0; f.preview(now,false); }
        ProjectSlot& info=f.info;
        if (f.op!=NewSong) {
            if ((f.changesRam() || f.op==EraseSong || f.op==NameSong) &&
                !info.used()) { toast(info.status()); return; }
            if (f.op==PreviousSong && !info.older()) { toast("NO PREVIOUS VERSION"); return; }
            if (f.op==CopySong && !info.empty()) { toast("CHOOSE EMPTY SLOT"); return; }
            if (f.op==RecoverSong && info.side[1-info.winner].state!=Damaged) {
                toast("NO DAMAGED COPY"); return;
            }
            if (!f.changesRam() && info.locked()) { toast(info.status()); return; }
        }
        const bool destructive=f.op==EraseSong || f.op==NameSong ||
            (f.op==SaveSong && info.used()) || (f.changesRam() && dirty());
        if (destructive && (!f.confirm || due(now,f.confirmUntil))) {
            f.confirm=true; f.confirmUntil=now+2500;
            message.n=0;
            return;
        }
        f.confirm=false;
        if (f.op==NewSong) {
            w.staged.init();
            if (installProject(w.staged)) { f.active=Slots; enter(Live); toast("NEW CONTROLLER"); }
            return;
        }
        if (f.op==LoadSong || f.op==PreviousSong || f.op==RecoverSong) {
            if (!info.fetch(w,f.op==PreviousSong)) { f.refresh=true; toast("READ FAILED"); return; }
            if (installProject(w.staged)) {
                if (f.op==RecoverSong) {
                    saved.music=true;
                    f.active=Slots;
                    f.op=CopySong;
                    toast("RECOVERED / COPY TO EMPTY SLOT");
                    return;
                }
                f.active=f.slot;
                toast(f.op==PreviousSong?"PREVIOUS LOADED":info.side[1-info.winner].state==Damaged?
                      "RECOVERED COPY":"PROJECT LOADED");
            }
            return;
        }
        ProjectSlot updated;
        updated.scan(w,f.slot);
        for (int j=0;j<2;++j) {
            const Generation& a=info.side[j];
            const Generation& b=updated.side[j];
            if (a.state!=b.state || a.serial!=b.serial || a.crc!=b.crc) {
                info=updated; toast("SLOT CHANGED / RETRY"); return;
            }
        }
        if (f.op==EraseSong) {
            if (!info.erase()) { f.refresh=true; toast("DELETE FAILED"); return; }
            if (f.active==f.slot) { f.active=Slots; saved.music=true; }
            toast("DELETED / RAM RETAINED");
            return;
        }
        if (f.op==NameSong && !info.fetch(w)) { f.refresh=true; toast("READ FAILED"); return; }
        Project& source=f.op==NameSong?w.staged:song;
        if (!info.save(w,source,f.draft)) { f.refresh=true; toast("SAVE FAILED / CHECK SLOT"); return; }
        if (f.op==SaveSong) { f.active=f.slot; saved.remember(song); }
        if (f.op==SaveSong || (f.op==NameSong && f.active==f.slot)) copyName(song.name,f.draft);
        toast(f.op==NameSong?"RENAMED":f.op==CopySong?"COPY VERIFIED":"SAVE VERIFIED");
    }
