    void fileLabel(int y,const char* name,Ink ink,int size=2) {
        int n=nameLength(name);
        label(18,y,name,ink,n>36?1:size);
    }
    void projects() {
        FileDesk& f=s->files;
        if (f.confirm) {
            label(12,48,f.question.data,Red);
            box(9,78,462,77,Panel); box(9,78,4,77,Red);
            label(21,88,f.details.data,White,f.details.n>35?1:2);
            if (f.lossPrompt)
                label(21,110,f.confirmed.data,Gray,1);
            label(21,133,"STOP TO CANCEL",Dim,1);
            knob(3,"CLICK TO CONFIRM",0,fileOp(f.op));
            return;
        }
        if (s->running || s->recording || s->dj.paused) {
            label(12,92,"STOP FIRST",Gold);
            return;
        }
        if (!f.available && f.op!=NewSong) {
            label(12,92,"DIRECTORY UNAVAILABLE",Red);
            knob(1,"ACTION",0,fileOp(f.op));
            knob(3,"CLICK",0,"RETRY");
            return;
        }
        if (f.fileSource()) {
            box(9,65,461,28,Raised); box(9,65,4,28,Blue);
            if (f.count) {
                fileLabel(45,f.rows[0].data,Dim,1);
                fileLabel(f.rows[1].n>36?76:72,f.selected(),White);
                if (!f.naming()) fileLabel(103,f.rows[2].data,Dim,1);
            } else fileLabel(72,"NO MATCHING FILES",Dim);
        } else if (f.op==NewSong) {
            fileLabel(78,"NEW STUDIO PROJECT",White);
        } else {
            b.start(f.op>=ExportSong?"EXPORT":"SAVE").add("  ").add(extension(f.type()));
            fileLabel(49,b.data,Gold,1);
            if (!f.naming()) {
                box(9,71,461,35,Raised);
                fileLabel(81,f.target.data,White);
            }
        }
        if (f.naming() && f.uses(2)) {
            int y=f.fileSource()?110:85;
            for (int j=0;j<FileDesk::Characters;++j) {
                int x=13+13*j;
                bool here=j==f.position;
                box(x,y,12,24,here?Red:Panel);
                char ch[2]={f.draft[j],0};
                label(x,y+5,ch,here?Bg:White);
            }
        }
        label(12,149,fileHint(),Dim,1);
        if (f.uses(0)) knob(0,"FILE",0,b.start().num(f.index+1).ch('/').num(f.count).data);
        knob(1,"ACTION",0,fileOp(f.op));
        if (f.uses(2)) {
            knob(2,"POSITION",f.position+1);
            char ch[2]={f.draft[f.position],0};
            knob(3,"CHARACTER / RUN",0,ch[0]==' '?"SPACE":ch);
        } else if (f.uses(3)) knob(3,"CLICK",0,"RUN");
    }
