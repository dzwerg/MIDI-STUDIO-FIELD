// SPDX-License-Identifier: MIT
#pragma once
#include "smf_write.hpp"
namespace msf {
enum { MaxFile=1024*1024, Slots=16, HeaderSize=24, Format=7 };
inline u32 getLE(const u8* b) {
    return u32(b[0])|(u32(b[1])<<8)|(u32(b[2])<<16)|(u32(b[3])<<24);
}
inline void putLE(u8* b,u32 word) {
    b[0]=word; b[1]=word>>8; b[2]=word>>16; b[3]=word>>24;
}
inline u32 checksum(const u8* b,u32 n,bool header=true) {
    // Reflected CRC-32, treating the checksum field itself as zero.
    static const u32 table[]={0x00000000,0x1db71064,0x3b6e20c8,0x26d930ac,
        0x76dc4190,0x6b6b51f4,0x4db26158,0x5005713c,0xedb88320,0xf00f9344,0xd6d6a3e8,
        0xcb61b38c,0x9b64c2b0,0x86d3d2d4,0xa00ae278,0xbdbdf21c};
    u32 crc=~0u;
    for (unsigned i=0;i<n;++i) {
        if (!header || i<20 || i>=24) crc^=b[i];
        crc=(crc>>4)^table[crc&15];
        crc=(crc>>4)^table[crc&15];
    }
    return ~crc;
}
inline bool printable(char c) { return c>=32 && c<=126; }
// Symmetric, little-endian, explicitly bounded. No struct padding or pointers.
struct ProjectStream {
    u8* bytes;
    u32 at,end;
    bool reading,ok;
    u16 open[128];
    u32 number(u32 value,int size,u32 low,u32 high) {
        if (!ok || at>end || unsigned(size)>end-at) { ok=false; return low; }
        if (reading) {
            value=0;
            for (int i=0;i<size;++i) value|=u32(bytes[at++])<<(8*i);
        } else {
            for (int i=0;i<size;++i) bytes[at++]=value>>(8*i);
        }
        if (value<low || value>high) { ok=false; return low; }
        return value;
    }
    void byte(u8& value,int high=127,int low=0) {
        u32 v=number(reading?0:value,1,low,high);
        if (reading) value=v;
    }
    void sign(i8& value,int lo,int hi) {
        u32 v=number(reading?0:value-lo,1,0,hi-lo);
        if (reading) value=int(v)+lo;
    }
    void half(u16& value,int high,int low=0) {
        u32 v=number(reading?0:value,2,low,high);
        if (reading) value=v;
    }
    void wide(u32& value,u32 high) {
        u32 v=number(reading?0:value,4,0,high);
        if (reading) value=v;
    }
    void pattern(Pattern& p) {
        byte(p.length,Steps,1); byte(p.rate,Rates-1); byte(p.swing,50);
        for (int i=0;i<Steps && ok;++i) {
            Step& s=p.steps[i];
            bool empty=!reading && !s.count && !s.gate && s.chance==100 && s.repeat==1 &&
                       !s.micro && !s.tie && !s.ccOn && !s.cc && !s.value;
            if (!number(!empty,1,0,1)) continue;
            byte(s.count,Voices); byte(s.gate,100); byte(s.chance,100);
            byte(s.repeat,8,1); sign(s.micro,-24,24); byte(s.tie,1); byte(s.ccOn,1);
            byte(s.cc,119); byte(s.value);
            for (int j=0;j<s.count && ok;++j) {
                Tone& n=s.tones[j];
                byte(n.pitch); byte(n.velocity,127,1); half(n.length,65535);
                for (int k=0;k<j;++k) if (s.tones[k].pitch==n.pitch) ok=false;
            }
        }
    }
    void take(Take& t,unsigned version) {
        byte(t.loop,1); wide(t.duration,LastTime); half(t.count,Events);
        if (!ok || (t.loop && (!t.duration || (version<7 && (t.duration<Bar || t.duration>128u*Bar || modulo(t.duration,Bar)))))) {
            ok=false; return;
        }
        clear(open);
        u32 prev=0;
        for (int i=0;i<t.count && ok;++i) {
            Point& e=t.points[i];
            wide(e.time,t.duration); byte(e.type,0xe0,0x80); byte(e.a); byte(e.b);
            if (reading) e.fresh=0;
            if (!ok || e.fresh || (e.type&15) || e.time<prev ||
                ((e.type==0xc0 || e.type==0xd0) && e.b)) { ok=false; return; }
            if (e.attack()) {
                if (e.time>=t.duration) { ok=false; return; }
                ++open[e.a];
            }
            if (e.release()) {
                if (!open[e.a]) { ok=false; return; }
                --open[e.a];
            }
            prev=e.time;
        }
        for (int p=0;p<128;++p) if (open[p]) ok=false;
    }
    void track(Track& t,unsigned version) {
        byte(t.channel,15); byte(t.input,Disabled); byte(t.source,Together);
        byte(t.mode,Drums); byte(t.velocity); byte(t.gate,100,1);
        sign(t.transpose,-48,48); sign(t.octave,-4,4);
        byte(t.mute,1); byte(t.solo,1); byte(t.arm,1); byte(t.enabled,1);
        Route& r=t.route;
        byte(r.thru,1); byte(r.local,1); byte(r.layer,1);
        byte(r.low,Keys-1); byte(r.high,Keys-1,r.low);
        controls(t);
        byte(t.patterns.selected,Banks-1);
        for (int j=0;j<Banks && ok;++j) pattern(t.patterns.banks[j]);
        if (ok) take(t.take,version);
    }
    void controls(Track& t) {
        Route& r=t.route;
        for (int j=0;j<4;++j) {
            byte(t.cc[j],119); byte(t.value[j]); byte(r.source[j],128);
            if (r.source[j]>=120 && r.source[j]!=128) ok=false;
            if (r.source[j]!=128) for(int k=0;k<j;++k)
                if (r.source[j]==r.source[k]) ok=false;
        }
    }
    void arp(ArpConfig& a) {
        byte(a.order,Played); byte(a.octaves,4,1);
        byte(a.rate,Rates-1); byte(a.gate,100,1); byte(a.swing,50); byte(a.hold,1);
    }
    void shape(Shape& s) {
        byte(s.count,Voices,1);
        for (int j=0;j<s.count && ok;++j) {
            sign(s.offset[j],-48,48);
            if (!j && s.offset[j]) ok=false;
            for (int k=0;k<j;++k) if (s.offset[k]==s.offset[j]) ok=false;
        }
    }
    void harmony(Track& t) {
        ArpConfig& a=t.arp;
        byte(a.enabled,1); arp(a);
        ChordConfig& chord=t.chord;
        byte(chord.enabled,1); byte(chord.selected,Banks-1);
        for (int i=0;i<Banks && ok;++i) {
            Shape& s=chord.shapes[i];
            shape(s);
        }
    }
    void patternOptions(Pattern& p) {
        byte(p.loop,1); byte(p.in,p.length-1); byte(p.out,p.length);
        if (p.out && p.out<=p.in) ok=false;
    }
    void voicing(Shape& shape) {
        sign(shape.inversion,1-shape.count,shape.count-1);
        sign(shape.octave,-4,4); byte(shape.velocity); sign(shape.transpose,-48,48);
    }
    void recorder(Track& t) {
        byte(t.recMode,StepRecord); byte(t.bars,128,1); byte(t.quant,Rates);
        if (reading && t.recMode==StepRecord) t.recMode=Overdub; // Step entry now belongs to SEQ.
    }
    void body(Project& p,const char* name,unsigned version) {
        for (int i=0;i<12;++i) {
            char c=char(number(reading?0:u8(name[i]),1,32,126));
            if (reading) p.name[i]=c;
        }
        if (reading) p.name[12]=0;
        half(p.bpm,300,30); byte(p.port,1); recorder(p.tracks[0]);
        byte(p.clockOut,1); byte(p.transportOut,1);
        byte(p.slave,1); byte(p.transportIn,1); byte(p.transportAuto,1);
        if ((p.slave && p.clockOut) || (p.transportIn && p.transportOut) ||
            (p.transportAuto && (p.transportOut!=(p.clockOut && !p.transportIn)))) ok=false;
        for (int i=0;i<Tracks && ok;++i) track(p.tracks[i],version);
        if (version>=2) {
            byte(p.sync,3,1);
            for (int i=0;i<Tracks;++i) byte(p.tracks[i].bus,1);
        }
        if (version>=3) for (int i=0;i<Tracks;++i) byte(p.tracks[i].route.inLink,2);
        if (version>=4) for (int i=0;i<Tracks && ok;++i) harmony(p.tracks[i]);
        if (version>=5) {
            byte(p.engines,Together); byte(p.manualArm,1);
        } else if (reading) {
            // Previous files stored only per-track masks and explicit arming.
            p.engines=Together;
            p.manualArm=1;
        }
        // Relative intervals drive playback. The reference pitch only
        // restores the note labels shown when a chord was learned.
        if (version>=6) for (Track& t:p.tracks)
            for (Shape& shape:t.chord.shapes) byte(shape.reference,127);
        if (version>=7) {
            for (Track& t:p.tracks) {
                if (&t!=p.tracks) recorder(t);
                for (Pattern& pattern:t.patterns.banks) patternOptions(pattern);
                for (Shape& shape:t.chord.shapes) voicing(shape);
                Take& take=t.take;
                wide(take.in,take.duration); wide(take.out,take.duration);
                if ((take.in || take.out) && take.in>=(take.out?take.out:take.duration)) ok=false;
            }
        } else if (reading) {
            for (Track& t:p.tracks) {
                t.recMode=p.tracks[0].recMode;
                t.bars=p.tracks[0].bars;
                t.quant=p.tracks[0].quant;
                // Keep the old combined playback mask only in PERFORMANCE.
                t.source&=p.engines;
            }
        }
    }
};
enum FileState { Missing, Valid, Damaged, Future, UnknownFile, IoError };
struct DiskWorkspace {
    u8 data[MaxFile];
    Project staged;
    ProjectStream stream;
    MidiRender renderer;
    MidiWriter writer;
    MidiReader reader;
    u32 encode(Project& p,const char* name,unsigned slot,u32 generation) {
        stream.bytes=data; stream.at=HeaderSize; stream.end=MaxFile;
        stream.reading=false; stream.ok=true;
        stream.body(p,name,Format);
        if (!stream.ok || slot>=Slots || !generation) return 0;
        data[0]='M';data[1]='S';data[2]='F';data[3]='P';
        putLE(data+4,Format|(HeaderSize<<16));
        putLE(data+8,stream.at); putLE(data+12,generation);
        putLE(data+16,slot); putLE(data+20,checksum(data,stream.at));
        return stream.at;
    }
    FileState decode(unsigned bytes,unsigned slot) {
        if (bytes<4 || data[0]!='M' || data[1]!='S' || data[2]!='F' || data[3]!='P')
            return UnknownFile;
        if (bytes<HeaderSize || bytes>MaxFile) return Damaged;
        const unsigned version=getLE(data+4)&65535;
        if (version>Format) return Future;
        if (getLE(data+16)!=slot) return UnknownFile;
        if (!version || getLE(data+4)>>16!=HeaderSize || getLE(data+8)!=bytes ||
            !getLE(data+12) || checksum(data,bytes)!=getLE(data+20)) return Damaged;
        staged.init();
        stream.bytes=data; stream.at=HeaderSize; stream.end=bytes;
        stream.reading=true; stream.ok=true;
        stream.body(staged,staged.name,version);
        return stream.ok && stream.at==bytes ? Valid : Damaged;
    }
};
static_assert(sizeof(DiskWorkspace)<=2097152,"file workspace exceeds memory ask");
} // namespace msf
