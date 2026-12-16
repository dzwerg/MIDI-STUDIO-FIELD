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
        if (f.confirm) {
            b.start("CLICK RED AGAIN / ").add(fileOp(f.op)).add(" ").num(f.slot+1,2);
            label(10,146,b.data,Red);
        } else {
            const char* const tips[]={"WRITE RAM TO SLOT","REPLACE RAM WITH SLOT","CLEAR RAM / KEEP ALL FILES",
                "CHANGE DISK TITLE ONLY","COPY RAM TO EMPTY SLOT","REMOVE BOTH COPIES / KEEP RAM","LOAD OLDER COPY TO RAM"};
            label(10,149,tips[f.op],Dim,1);
            right(470,149,"LIFT/DROP MIDI  /  RED OK",Red,1);
        }
        knob(0,"SLOT",f.slot+1);
        knob(1,"ACTION",0,fileOp(f.op));
        knob(2,"POSITION",f.position+1);
        char c[2]={f.draft[f.position],0};
        knob(3,"CHARACTER",0,c[0]==' '?"SPACE":c);
    }
