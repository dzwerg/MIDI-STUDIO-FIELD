    void projects() {
        const FileDesk& f=s->files;
        const ProjectSlot& info=f.info;
        b.start("RAM ");
        if (f.active<Slots) b.num(f.active+1,2);
        else b.add("--");
        label(10,66,b.data,Dim);
        label(116,66,s->song.name,White);
        const char* state=s->running?"STOP FIRST":!f.available?"WAIT":f.refresh?"READING":info.status();
        right(469,67,state,s->running || info.locked()?Red:Mint,1);
        b.start("DISK ").num(f.slot+1,2);
        label(10,90,b.data,Blue);
        label(116,90,!f.refresh && info.used()?info.newest().title:"------------",Gray);
        if (!f.refresh && info.used()) {
            b.start("REV ").num(int(info.newest().serial&0x7fffffffu));
            right(469,93,b.data,Dim,1);
        }
        label(10,116,"NAME",Gold);
        for (int i=0;i<12;++i) {
            char c[2]={f.draft[i],0};
            int x=115+i*18;
            box(x,113,16,22,i==f.position?Gold:Raised);
            label(x+2,117,c,i==f.position?Bg:White);
        }
        const char* const tips[]={"SAVE PROJECT TO SLOT","OPEN SELECTED PROJECT","START FRESH / KEEP FILES",
            "RENAME SAVED PROJECT","COPY TO EMPTY SLOT","REMOVE BOTH COPIES / KEEP RAM",
            "OPEN OLDER COPY","RESCUE GOOD COPY TO RAM"};
        label(10,149,tips[f.op],Dim,1);
        right(470,149,"SYNTH MIDI FILES   /   RED RUN",Red,1);
        knob(0,"SLOT",f.slot+1);
        knob(1,"ACTION",0,fileOp(f.op));
        knob(2,"POSITION",f.position+1);
        char c[2]={f.draft[f.position],0};
        knob(3,"CHARACTER / RUN",0,c[0]==' '?"SPACE":c);
        if (f.confirm) {
            b.start("RED ").add(fileOp(f.op));
            if (f.op!=NewSong) b.add(" SLOT ").num(f.slot+1,2);
            dialog(f.changesRam()?"DISCARD UNSAVED CHANGES?":f.op==EraseSong?"DELETE BOTH COPIES?":
                   f.op==NameSong?"RENAME SAVED PROJECT?":"OVERWRITE SAVED PROJECT?",b.data);
        }
    }
