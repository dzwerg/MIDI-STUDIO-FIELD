// SPDX-License-Identifier: MIT
#pragma once
#include "files.hpp"
namespace msf {
inline DiskWorkspace* workspace() {
    return static_cast<DiskWorkspace*>(op1f_memory(&op1f_card_midi_studio,1));
}
struct Generation {
    FileState state;
    u32 serial,crc;
    char title[13];
    bool good() const { return state==Valid; }
    bool locked() const { return state==Future || state==UnknownFile || state==IoError; }
};
struct ProjectSlot {
    Generation side[2];
    u8 slot,winner;
    const Generation& newest() const { return side[winner]; }
    bool used() const { return newest().good(); }
    bool older() const { return side[1-winner].good(); }
    bool empty() const { return side[0].state==Missing && side[1].state==Missing; }
    bool locked() const { return side[0].locked() || side[1].locked() || (!used() && !empty()); }
    const char* status() const {
        if (empty()) return "EMPTY";
        if (side[0].state==IoError || side[1].state==IoError) return "I/O ERROR";
        if (side[0].state==Future || side[1].state==Future) return "NEW FORMAT";
        if (side[0].state==UnknownFile || side[1].state==UnknownFile) return "PROTECTED";
        if (!used()) return "DAMAGED";
        if (side[1-winner].state==Damaged) return "RECOVERED";
        return older()?"A + B":"OK";
    }
    void filename(Text& text,int index) const {
        text.start("msf").num(slot+1,2).add(index?"b.msf":"a.msf");
    }
    void read(DiskWorkspace& w,int index,Generation& g) const {
        Text name; filename(name,index);
        int n=op1f_read(&op1f_card_midi_studio,0,name.data,w.data,MaxFile);
        clear(g);
        if (n<0) {
            g.state=n==OP1F_NO_FILE?Missing:n==OP1F_TOO_LARGE?UnknownFile:IoError;
            return;
        }
        g.state=w.decode(n,slot);
        // A damaged fallback can still be replaced by SAVE or DELETE.
        // Include all bytes, even the stored checksum, in the confirmation.
        if (g.state==Damaged) g.crc=checksum(w.data,n,false);
        if (g.good()) {
            g.serial=getLE(w.data+12); g.crc=getLE(w.data+20);
            copyName(g.title,w.staged.name);
        }
    }
    void scan(DiskWorkspace& w,int id) {
        slot=id;
        read(w,0,side[0]); read(w,1,side[1]);
        winner=side[1].good() && (!side[0].good() || int(side[1].serial-side[0].serial)>0);
    }
    bool fetch(DiskWorkspace& w,bool previous=false) const {
        int i=previous ? 1-winner : winner;
        if (!side[i].good()) return false;
        Generation actual;
        read(w,i,actual);
        return actual.good() && actual.serial==side[i].serial && actual.crc==side[i].crc;
    }
    bool save(DiskWorkspace& w,Project& p,const char* title) {
        if (slot>=Slots || locked()) return false;
        int target=used()?1-winner:0;
        u32 serial=used()?newest().serial+1:1;
        if (!serial) serial=1;
        u32 n=w.encode(p,title,slot,serial);
        if (!n) return false;
        const u32 expected=getLE(w.data+20);
        Text name; filename(name,target);
        int result=op1f_write(&op1f_card_midi_studio,0,name.data,w.data,n);
        if (result!=int(n)) return false;
        Generation actual;
        read(w,target,actual);
        if (!actual.good() || actual.serial!=serial || actual.crc!=expected) return false;
        side[target]=actual;
        winner=target;
        return true;
    }
    bool erase() {
        if (slot>=Slots || locked() || !used()) return false;
        // Remove the fallback first. A failed operation leaves the current copy.
        for (int j=0;j<2;++j) {
            int sideId=j?winner:1-winner;
            if (side[sideId].state==Missing) continue;
            Text name; filename(name,sideId);
            if (op1f_remove(&op1f_card_midi_studio,0,name.data)!=0) return false;
            clear(side[sideId]);
        }
        return true;
    }
};
enum FileOp { SaveSong, LoadSong, NewSong, NameSong, CopySong, EraseSong, PreviousSong, RecoverSong, FileOps };
inline const char* fileOp(int op) {
    static const char* const labels[]={"SAVE","LOAD","NEW","RENAME","COPY","DELETE","PREVIOUS","RECOVER"};
    return labels[op];
}
struct FileDesk {
    ProjectSlot info;
    u32 confirmUntil,refreshAt;
    char draft[13];
    u8 slot,op,position,active;
    bool confirm,refresh,available;
    void init(const Project& p) {
        clear(*this);
        active=Slots;
        copyName(draft,p.name);
    }
    bool changesRam() const {
        return op==NewSong || op==LoadSong || op==PreviousSong || op==RecoverSong;
    }
    void open(const Project& p) {
        op=SaveSong;
        if (active<Slots) slot=active;
        copyName(draft,p.name);
        confirm=false; refresh=true; refreshAt=0;
        available=false;
    }
    void preview(u32 now,bool running) {
        if (confirm && due(now,confirmUntil)) confirm=false;
        if (running || !refresh || (refreshAt && !due(now,refreshAt))) return;
        DiskWorkspace* w=workspace();
        available=w!=0;
        if (!w) return;
        info.scan(*w,slot);
        refresh=false;
    }
    void turn(int k,int d) {
        confirm=false;
        if (k==0) slot=limit(slot+d,0,Slots-1);
        if (k==1) op=limit(op+d,0,FileOps-1);
        if (k==2) position=limit(position+d,0,11);
        if (k==3) {
            static const char letters[]=" ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.";
            int i=0;
            while (letters[i] && letters[i]!=draft[position]) ++i;
            if (!letters[i]) i=0;
            int n=sizeof(letters)-1;
            draft[position]=letters[(i+d+4*n)%n];
        }
    }
};
} // namespace msf
