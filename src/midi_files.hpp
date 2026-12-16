// SPDX-License-Identifier: MIT
#pragma once
#include "storage.hpp"
namespace msf {
inline char lower(char c) { return c>='A' && c<='Z'?c+32:c; }
inline bool sameName(const char* a,const char* b) {
    while (*a && lower(*a)==lower(*b)) { ++a; ++b; }
    return !*a && !*b;
}
inline bool midiName(const char* name,int n) {
    for (int j=0;j<n;++j) if (name[j]=='/' || name[j]=='\\') return false;
    return (n>4 && sameName(name+n-4,".mid")) || (n>5 && sameName(name+n-5,".midi"));
}
struct MidiDesk {
    enum { MaxNames=128, ListRoom=10240 };
    char names[MaxNames][40];
    Text target;
    u16 count,index;
    u8 mode,filter,format,bars;
    bool visible,confirm,available;
    u32 until;
    const char* selected() const { return index<count?names[index]:""; }
    void init() {
        count=index=mode=filter=0; format=1; bars=4;
        visible=confirm=available=false; target.start();
    }
    void scan(DiskWorkspace& w) {
        char* list=reinterpret_cast<char*>(w.data);
        int n=op1f_list(&op1f_card_midi_studio,0,list,ListRoom);
        available=n>=0; target.start(); count=0;
        if (!available) return;
        // The export namespace extends beyond the visible browser entries.
        u32 taken[32];
        clear(taken);
        int pos=0;
        for (int i=0;i<n && pos<ListRoom;++i) {
            const char* name=list+pos;
            int len=0;
            while (pos+len<ListRoom && name[len]) ++len;
            if (pos+len>=ListRoom) break;
            pos+=len+1;
            if (len>39 || !midiName(name,len)) continue;
            if (len==13 && sameName(name+9,".mid")) {
                int id=0;
                bool match=true;
                for (int j=0;j<6;++j) if (lower(name[j])!="studio"[j]) match=false;
                for (int j=6;j<9;++j) {
                    if (name[j]<'0' || name[j]>'9') { match=false; break; }
                    id=id*10+name[j]-'0';
                }
                if (match) taken[id>>5]|=1u<<(id&31);
            }
            if (count>=MaxNames) continue;
            for (int k=0;k<=len;++k) names[count][k]=name[k];
            ++count;
        }
        if (index>=count) index=count?count-1:0;
        for (int i=1;i<=999;++i) {
            if (taken[i>>5] & (1u<<(i&31))) continue;
            target.start("studio").num(i,3).add(".mid");
            return;
        }
        target.start();
    }
    void turn(int k,int d) {
        confirm=false;
        if (k==0 && count) index=limit(index+d,0,count-1);
        if (k==1) mode=limit(mode+d,ImportMidi,ExportMix);
        if (k==2) {
            if (mode==ImportMidi) filter=limit(filter+d,0,16);
            else format=limit(format+d,0,1);
        }
        if (k==3) bars=limit(bars+d,1,128);
    }
    SmfResult load(DiskWorkspace& w,unsigned bpm) {
        if (!available || !count || index>=count) return NoFilename;
        const char* name=selected();
        int n=op1f_read(&op1f_card_midi_studio,0,name,w.data,MaxFile);
        if (n<0) return MidiIo;
        SmfResult result=w.reader.read(w.data,n,w.staged,filter,filter?bpm:0);
        if (result!=MidiOk) return result;
        copyName(w.staged.name,"            ");
        for (int j=0;j<12 && name[j] && name[j]!='.';++j)
            w.staged.name[j]=printable(name[j])?name[j]:'_';
        return MidiOk;
    }
    SmfResult save(DiskWorkspace& w,Project& song) {
        if (!available || !target.n) return NoFilename;
        int exists=op1f_read(&op1f_card_midi_studio,0,target.data,w.data,1);
        if (exists!=OP1F_NO_FILE) return exists>=0 || exists==OP1F_TOO_LARGE ? MidiExists : MidiIo;
        SmfResult result=w.renderer.render(song,w.staged,mode,bars);
        if (result!=MidiOk) return result;
        u32 n=w.writer.write(w.staged,w.data,MaxFile,format);
        if (!n) return TooFull;
        u32 crc=checksum(w.data,n,false);
        if (op1f_write(&op1f_card_midi_studio,0,target.data,w.data,n)!=int(n)) return MidiIo;
        if (op1f_read(&op1f_card_midi_studio,0,target.data,w.data,MaxFile)!=int(n) ||
            checksum(w.data,n,false)!=crc) return MidiIo;
        return MidiOk;
    }
};
} // namespace msf
