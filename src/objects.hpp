// SPDX-License-Identifier: MIT
#pragma once
#include "files.hpp"
namespace msf {
// A typed object deliberately omits the playback flags and MIDI endpoints.
// Decoding populates the staging area before any change to the live project.
enum ObjectKind { SeqFile, SeqBank, MidFile, ArpFile, ChordFile, ChordBank, ControlFile,
                  StudioFile, LegacyFile, UnknownKind };
inline const char* extension(unsigned kind) {
    static const char* const types[]={".seq",".sqb",".mid",".arp",".chd",".chb",".ctl",".prj",".msf",""};
    return types[kind<UnknownKind?kind:unsigned(UnknownKind)];
}
struct ObjectCodec {
    static void singlePattern(ProjectStream& s,Pattern& p) {
        s.pattern(p); s.patternOptions(p);
    }
    static void singleShape(ProjectStream& s,Shape& shape) {
        s.shape(shape); s.byte(shape.reference,127); s.voicing(shape);
    }
    static void body(ProjectStream& s,int kind,Track& t) {
        if (kind==SeqFile) singlePattern(s,t.patterns.current());
        else if (kind==SeqBank) {
            s.byte(t.patterns.selected,Banks-1);
            for (Pattern& p:t.patterns.banks) singlePattern(s,p);
        } else if (kind==ControlFile) s.controls(t);
        else if (kind==ChordFile) singleShape(s,t.chord.current());
        else if (kind==ChordBank) {
            s.byte(t.chord.selected,Banks-1);
            for (Shape& shape:t.chord.shapes) singleShape(s,shape);
        } else if (kind==ArpFile) s.arp(t.arp);
        else s.ok=false;
    }
    static u32 encode(DiskWorkspace& w,int kind,Track& t) {
        ProjectStream& s=w.stream;
        s.bytes=w.data; s.at=HeaderSize; s.end=MaxFile;
        s.ok=true; s.reading=false;
        body(s,kind,t);
        if (!s.ok) return 0;
        u8* b=w.data;
        b[0]='M'; b[1]='S'; b[2]='F'; b[3]='O';
        putLE(b+4,1u|(HeaderSize<<16)); putLE(b+8,s.at);
        putLE(b+12,kind); putLE(b+16,0); putLE(b+20,checksum(b,s.at));
        return s.at;
    }
    static bool decode(DiskWorkspace& w,int kind,u32 size) {
        const u8* b=w.data;
        if (size<HeaderSize || size>MaxFile || b[0]!='M' || b[1]!='S' || b[2]!='F' || b[3]!='O' ||
            getLE(b+4)!=(1u|(HeaderSize<<16)) || getLE(b+8)!=size || getLE(b+12)!=u32(kind) ||
            getLE(b+16)!=0 || getLE(b+20)!=checksum(b,size)) return false;
        ProjectStream& s=w.stream;
        s.bytes=w.data; s.at=HeaderSize; s.end=size;
        s.ok=true; s.reading=true;
        Track& t=w.staged.tracks[0];
        t.init(0);
        body(s,kind,t);
        return s.ok && s.at==size;
    }
    static void apply(int kind,Track& from,Track& to) {
        if (kind==SeqFile) to.patterns.current()=from.patterns.current();
        if (kind==SeqBank) to.patterns=from.patterns;
        if (kind==ChordFile) to.chord.current()=from.chord.current();
        if (kind==ChordBank) {
            bool enabled=to.chord.enabled;
            to.chord=from.chord; to.chord.enabled=enabled;
        }
        if (kind==ControlFile) for (int j=0;j<4;++j) {
            to.cc[j]=from.cc[j]; to.value[j]=from.value[j]; to.route.source[j]=from.route.source[j];
        }
        if (kind==ArpFile) {
            bool enabled=to.arp.enabled;
            to.arp=from.arp; to.arp.enabled=enabled;
        }
    }
};
// Conversion from SMF is optional and can be lossy. Exact patterns use MSFO.
// Record the reason for every approximation before offering the result.
enum ImportLoss { TimingLoss=1, VoiceLoss=2, CcLoss=4, OtherLoss=8, PartLoss=16, LengthLoss=32 };
struct PatternImport {
    static bool convert(const Take& t,Pattern& p,int rate,unsigned& loss) {
        p.init(); p.rate=rate;
        unsigned grid=unit(rate)*PerTick;
        u32 length=quotient(t.duration+grid-1,grid);
        if (length>Steps || modulo(t.duration,grid)) loss|=LengthLoss;
        p.resize(limit(length,1,Steps));
        int pending[128];
        for (int& v:pending) v=-1;
        bool any=false;
        for (int j=0;j<t.count;++j) {
            const Point& e=t.points[j];
            if (e.release()) {
                int n=pending[e.a];
                if (n<0) { loss|=VoiceLoss; continue; }
                const Point& on=t.points[n];
                pending[e.a]=-1;
                int at=quotient(on.time+grid/2,grid);
                Step& dest=p.steps[at];
                int index=dest.find(e.a);
                if (index<0) return false;
                int ticks=quotient(e.time-on.time+PerTick/2,PerTick);
                if (ticks<=0 || ticks>65535 || modulo(e.time-on.time,PerTick)) loss|=TimingLoss;
                dest.tones[index].length=limit(ticks,1,65535);
                if (e.b!=64) loss|=OtherLoss;
                continue;
            }
            if (!e.attack() && e.type!=0xb0) { loss|=OtherLoss; continue; }
            int at=quotient(e.time+grid/2,grid);
            if (at>=Steps) { loss|=LengthLoss; continue; }
            if (at>=p.length) { p.resize(at+1); loss|=LengthLoss; }
            Step& dest=p.steps[at];
            int raw=int(e.time)-int(at*grid);
            int pct=limit((raw*100)/int(grid),-24,24);
            if (!dest.count && !dest.ccOn) dest.micro=pct;
            if (int(at*grid)+p.offset(at)*PerTick!=int(e.time)) loss|=TimingLoss;
            if (e.type==0xb0) {
                if (dest.ccOn || e.a>=120) { loss|=CcLoss; continue; }
                dest.ccOn=1; dest.cc=e.a; dest.value=e.b;
            } else {
                if (pending[e.a]>=0 || dest.find(e.a)>=0 || dest.put(e.a,e.b)<0) {
                    loss|=VoiceLoss; continue;
                }
                pending[e.a]=j;
            }
            any=true;
        }
        return any;
    }
};
} // namespace msf
