// SPDX-License-Identifier: MIT
#pragma once
#include "named.hpp"
namespace msf {
enum FileOp { SaveSong, LoadSong, SaveAs, NameSong, CopySong, EraseSong, NewSong, SaveBank,
              ImportSong, ExportSong, ExportAll, ExportPatterns, ExportPerformance, FileOps };
inline const char* fileOp(int op) {
    static const char* const names[]={"SAVE","LOAD","SAVE AS","RENAME","COPY","DELETE","NEW","SAVE BANK",
        "IMPORT MID","EXPORT MID","ALL TAKES","PATTERNS","MIX"};
    return names[op];
}
inline int contextKind(int mode) {
    static const int types[]={ControlFile,SeqFile,MidFile,UnknownKind,ArpFile,ChordFile,StudioFile};
    return types[mode];
}
inline void projectTitle(char* title,const char* file) {
    copyName(title,"            ");
    int n=stemLength(file);
    for (int j=0;j<12 && j<n;++j) title[j]=file[j];
}
// SAVE follows only the matching type, track and internal memory. Filename
// associations belong to this session and never change the project format.
struct FileNames {
    Text project,tracks[Tracks][2*Banks+5];
    Text& current(int kind,int i,const Track& t) {
        if (kind==StudioFile) return project;
        int n=kind==SeqFile?t.patterns.selected:kind==ChordFile?Banks+t.chord.selected:
              2*Banks+(kind==MidFile?0:kind==SeqBank?1:kind==ChordBank?2:kind==ArpFile?3:4);
        return tracks[i][n];
    }
    void relink(const char* from,const char* to) {
        if (sameName(project.data,from)) project.start(to);
        for (auto& row:tracks) for (Text& entry:row) if (sameName(entry.data,from)) entry.start(to);
    }
    void bank(int kind,int i) {
        int base=kind==SeqBank?0:Banks;
        for (int j=0;j<Banks;++j) tracks[i][base+j].start();
    }
};
struct FileDesk {
    enum { Characters=35 };
    FileNames saved;
    Text rows[3],target,focus,question,details,confirmed;
    char draft[Characters+1];
    Stamp expected;
    u32 recoveryCRC,recoverySerial;
    bool lossPrompt;
    int index,count;
    u8 kind,op,position,format,bars,filter;
    bool confirm,available,refresh,resetDraft;
    const char* selected() const { return rows[1].data; }
    bool offers(int action) const {
        if (action<=EraseSong) return true;
        if (action==NewSong || action==ExportPerformance || action==ExportPatterns) return kind==StudioFile;
        if (action==SaveBank) return kind==SeqFile || kind==ChordFile;
        if (action==ImportSong) return kind==SeqFile || kind==StudioFile;
        if (action==ExportSong) return kind==SeqFile || kind==MidFile;
        return action==ExportAll && (kind==MidFile || kind==StudioFile);
    }
    bool fileSource() const { return op==LoadSong || op==ImportSong || op==NameSong || op==CopySong || op==EraseSong; }
    bool naming() const { return op==SaveAs || op==NameSong || op==CopySong || op==SaveBank || op>=ExportSong; }
    unsigned mask() const { return fileMask(op==ImportSong?int(MidFile):int(kind)); }
    int type() const {
        if (op==SaveBank) return kind==SeqFile?SeqBank:ChordBank;
        if (op>=ExportSong) return MidFile;
        if (fileSource() && count) return fileKind(selected());
        return kind;
    }
    bool uses(int k) const {
        if (confirm) return k==3;
        if (!k) return fileSource() && count;
        if (k==1) return true;
        if (fileSource() && !count) return false;
        return k==3 || naming();
    }
    void init() {
        clear(*this); bars=4; format=1;
    }
    void open(int source,int active,Project& song) {
        kind=source; op=SaveSong; index=count=position=0;
        confirm=available=false; refresh=resetDraft=true;
        focus=saved.current(kind,active,song.tracks[active]);
        target.start();
        for (Text& row:rows) row.start();
    }
    void changeTrack(int active,Project& song) {
        if (kind==StudioFile) return;
        confirm=false;
        if (fileSource()) return; // A user may deliberately load into another track.
        focus=saved.current(kind,active,song.tracks[active]);
        refresh=resetDraft=true;
    }
    void draftName(const char* base) {
        int n=stemLength(base);
        position=0;
        for (int i=0;i<Characters;++i) draft[i]=i<n?base[i]:' ';
        draft[Characters]=0;
    }
    void finishName() {
        target.start();
        int a=0,b=Characters;
        while (a<b && draft[a]==' ') ++a;
        while (b>a && draft[b-1]==' ') --b;
        while (a<b) target.ch(draft[a++]);
        if (target.n) target.add(extension(type()));
    }
    void defaults(int active,Project& song,const Directory& dir,DiskWorkspace& w) {
        Track& t=song.tracks[active];
        int k=type();
        if (op>=ExportSong) dir.next(target,"studio",".mid",w);
        else if (fileSource()) target.start(selected());
        else {
            target=saved.current(k,active,t);
            if (!target.n) {
                if (k==StudioFile) {
                    int n=12;
                    while (n && song.name[n-1]==' ') --n;
                    for (int j=0;j<n;++j) {
                        char c=song.name[j];
                        target.ch(c=='/' || c=='\\' || c==':' || c=='.'?'_':c);
                    }
                    if (!target.n) target.start("UNTITLED");
                } else {
                    target.start("T").num(active+1);
                    if (k==SeqFile) target.add("-P").num(t.patterns.selected+1,2);
                    if (k==ChordFile) target.add("-C").num(t.chord.selected+1,2);
                    if (k==MidFile) target.add("-TAKE");
                    if (k==ControlFile) target.add("-CC");
                    if (k==ArpFile) target.add("-ARP");
                    if (k==SeqBank || k==ChordBank) target.add("-BANK");
                }
                target.add(extension(k));
            }
        }
        if (naming()) { draftName(target.data); finishName(); }
    }
    void scan(int active,Project& song,DiskWorkspace& w) {
        Directory dir;
        available=dir.read(w);
        refresh=false;
        if (!available) { confirm=false; count=0; return; }
        count=dir.select(mask(),index,rows,focus.data);
        focus.start();
        if (resetDraft) defaults(active,song,dir,w);
        resetDraft=false;
    }
    void turn(int k,int d) {
        confirm=false;
        if (k==0 && fileSource() && count) {
            index=limit(index+d,0,count-1);
            refresh=resetDraft=true;
            focus.start();
        }
        if (k==1) {
            int dir=d>0?1:-1;
            int next=op;
            for (int j=op+dir;d && j>=0 && j<FileOps;j+=dir)
                if (offers(j)) { next=j; d-=dir; }
            if (next==op) return;
            unsigned old=mask();
            op=next;
            if (old!=mask()) { index=0; focus.start(); }
            refresh=resetDraft=true;
        }
        if (naming() && k==2) position=limit(position+d,0,Characters-1);
        if (naming() && k==3) {
            static const char alphabet[]=" ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_abcdefghijklmnopqrstuvwxyz";
            int n=sizeof(alphabet)-1;
            int i=0;
            while (i<n && alphabet[i]!=draft[position]) ++i;
            draft[position]=alphabet[(i+d+4*n)%n];
            finishName();
        }
    }
};
} // namespace msf
