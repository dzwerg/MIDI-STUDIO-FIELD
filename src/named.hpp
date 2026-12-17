// SPDX-License-Identifier: MIT
#pragma once
#include "storage.hpp"
namespace msf {
inline char lower(char c) { return c>='A' && c<='Z'?c+32:c; }
inline bool sameName(const char* a,const char* b) {
    while (*a && lower(*a)==lower(*b)) { ++a; ++b; }
    return !*a && !*b;
}
inline int nameLength(const char* name) {
    int n=0;
    while (n<40 && name[n]) ++n;
    return n;
}
inline bool flatName(const char* name,int n) {
    if (!n || n>=40 || name[0]=='.' || name[0]==' ' || name[n-1]==' ') return false;
    for (int j=0;j<n;++j) {
        char c=name[j];
        if (!printable(c) || c=='/' || c=='\\' || c==':') return false;
    }
    return true;
}
inline bool midiName(const char* name,int n) {
    if (!flatName(name,n)) return false;
    return (n>4 && sameName(name+n-4,".mid")) || (n>5 && sameName(name+n-5,".midi"));
}
inline int fileKind(const char* name) {
    int len=nameLength(name);
    if (!flatName(name,len) || len<5) return UnknownKind;
    if (midiName(name,len)) return MidFile;
    for (int k=0;k<UnknownKind;++k)
        if (sameName(name+len-4,extension(k))) return k;
    return UnknownKind;
}
inline unsigned fileMask(int kind) {
    unsigned mask=1u<<kind;
    if (kind==SeqFile) mask|=1u<<SeqBank;
    if (kind==ChordFile) mask|=1u<<ChordBank;
    if (kind==StudioFile) mask|=1u<<LegacyFile;
    return mask;
}
inline int stemLength(const char* name) {
    int len=nameLength(name);
    return len-(len>5 && sameName(name+len-5,".midi")?5:4);
}
// The 1 MiB scratch buffer is shared with codecs. Never retain a pointer
// to it across a file operation. A full listing cannot authorize creation.
struct Directory {
    const char* names;
    int count,bytes;
    bool read(DiskWorkspace& w) {
        names=reinterpret_cast<char*>(w.data);
        int n=op1f_list(&op1f_card_midi_studio,0,reinterpret_cast<char*>(w.data),MaxFile);
        count=bytes=0;
        if (n<0 || n>MaxFile) return false;
        for (int i=0;i<n;++i) {
            if (MaxFile-bytes<40) return false;
            int len=nameLength(names+bytes);
            if (!len || len>=40) return false;
            bytes+=len+1;
        }
        if (MaxFile-bytes<40) return false;
        count=n;
        return true;
    }
    // FAT folds case. Reject an ambiguous directory on other filesystems too.
    int matches(const char* name,Text& exact) const {
        int n=0;
        for (int pos=0;pos<bytes;) {
            const char* p=names+pos;
            if (sameName(name,p)) { exact.start(p); ++n; }
            pos+=nameLength(p)+1;
        }
        return n;
    }
    int select(unsigned mask,int& index,Text* rows,const char* focus="") const {
        int total=0;
        for (int pos=0;pos<bytes;) {
            const char* p=names+pos;
            if (mask&(1u<<fileKind(p))) {
                if (*focus && sameName(focus,p)) index=total;
                ++total;
            }
            pos+=nameLength(p)+1;
        }
        index=total?limit(index,0,total-1):0;
        for (int j=0;j<3;++j) rows[j].start();
        int i=0;
        for (int pos=0;pos<bytes && i<=index+1;) {
            const char* p=names+pos;
            if (mask&(1u<<fileKind(p))) {
                if (i>=index-1) rows[i-index+1].start(p);
                ++i;
            }
            pos+=nameLength(p)+1;
        }
        return total;
    }
    // Find the first unused numbered destination. One bit per possible
    // entry plus one suffices, even if a directory contains numeric gaps.
    void next(Text& name,const char* prefix,const char* suffix,DiskWorkspace& w) const {
        u8* used=reinterpret_cast<u8*>(&w.staged);
        static_assert(sizeof(Project)>MaxFile/8+1,"temporary filename set");
        for (int i=0;i<=(count+1)/8;++i) used[i]=0;
        int n=nameLength(prefix);
        for (int pos=0;pos<bytes;) {
            const char* p=names+pos;
            pos+=nameLength(p)+1;
            int j=0;
            while (j<n && lower(p[j])==lower(prefix[j])) ++j;
            if (j!=n) continue;
            int id=0;
            while (p[j]>='0' && p[j]<='9' && id<=count) id=id*10+(p[j++]-'0');
            if (id>0 && id<=count+1 && sameName(p+j,suffix)) used[id>>3]|=1u<<(id&7);
        }
        int id=1;
        while (id<=count && (used[id>>3]&(1u<<(id&7)))) ++id;
        name.start(prefix).num(id,3).add(suffix);
    }
};
struct Stamp {
    int bytes;
    u32 crc;
    bool missing() const { return bytes==OP1F_NO_FILE; }
    bool same(const Stamp& b) const { return bytes==b.bytes && crc==b.crc; }
    static Stamp read(DiskWorkspace& w,const char* name) {
        int n=op1f_read(&op1f_card_midi_studio,0,name,w.data,MaxFile);
        return Stamp{n,n>0?checksum(w.data,n,false):0};
    }
    bool check(DiskWorkspace& w,const char* name) const {
        return same(read(w,name));
    }
    static bool write(DiskWorkspace& w,const char* name,int n) {
        if (n<1 || n>MaxFile) return false;
        const Stamp wanted={n,checksum(w.data,n,false)};
        return op1f_write(&op1f_card_midi_studio,0,name,w.data,n)==n && wanted.check(w,name);
    }
};
// A transaction always starts by resolving the displayed name again.
// Changing even the stored checksum byte invalidates a confirmation.
struct FileTransaction {
    Text name,backup;
    Stamp old;
    bool owned;
    const char* inspect(DiskWorkspace& w,const char* selected,bool require) {
        if (fileKind(selected)==UnknownKind) return "INVALID NAME";
        Directory d;
        if (!d.read(w)) return "DIRECTORY UNAVAILABLE";
        name.start(selected); backup.start(); owned=false;
        int matches=d.matches(selected,name);
        if (matches>1) return "AMBIGUOUS NAME";
        if (matches && !require) {
            Text stem;
            stem.start();
            int len=stemLength(name.data);
            for (int j=0;j<len && j<25;++j) stem.ch(name.data[j]);
            stem.ch('~');
            d.next(backup,stem.data,extension(fileKind(name.data)),w);
        }
        old=Stamp::read(w,name.data);
        if (old.bytes<0 && !old.missing()) return "READ FAILED";
        if (bool(matches)==old.missing() || (require && old.missing())) return "FILE CHANGED / RETRY";
        return 0;
    }
    // Make and verify a recovery copy before overwriting. Open Field also
    // writes atomically. A failed transfer never triggers source deletion.
    const char* protect(DiskWorkspace& w) {
        if (old.missing()) return 0;
        if (!backup.n || !Stamp::read(w,backup.data).missing() || !old.check(w,name.data))
            return "FILE CHANGED / RETRY";
        if (!Stamp::write(w,backup.data,old.bytes)) return "BACKUP FAILED / ORIGINAL SAFE";
        owned=true;
        if (!old.check(w,name.data)) return "FILE CHANGED / RETRY";
        return 0;
    }
    const char* replace(DiskWorkspace& w,u32 n) {
        if (!n || n>MaxFile || (!old.missing() && !owned)) return "SAVE FAILED";
        if (!Stamp::write(w,name.data,n)) return owned?"WRITE FAILED / BACKUP KEPT":"WRITE FAILED";
        // Keep a visible previous generation of a project. Temporary
        // safety copies of presets are removed only if still byte-identical.
        if (owned && fileKind(name.data)!=StudioFile &&
            (!old.check(w,backup.data) || op1f_remove(&op1f_card_midi_studio,0,backup.data)!=0))
            return "SAVED / BACKUP KEPT";
        return 0;
    }
    const char* erase(DiskWorkspace& w) const {
        if (old.bytes<0 || !old.check(w,name.data)) return "FILE CHANGED / RETRY";
        if (op1f_remove(&op1f_card_midi_studio,0,name.data)!=0) return "DELETE FAILED";
        return 0;
    }
    const char* duplicate(DiskWorkspace& w,const char* to,bool move) const {
        FileTransaction dest;
        const char* error=dest.inspect(w,to,false);
        if (error) return error;
        if (!dest.old.missing()) return "NAME IN USE";
        if (fileKind(to)!=fileKind(name.data) || !old.check(w,name.data)) return "FILE CHANGED / RETRY";
        if (!Stamp::write(w,dest.name.data,old.bytes)) return "COPY FAILED / ORIGINAL SAFE";
        if (move && erase(w)) return "COPY OK / ORIGINAL KEPT";
        return 0;
    }
};
} // namespace msf
