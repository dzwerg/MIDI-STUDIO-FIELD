// SPDX-License-Identifier: MIT
#pragma once
#include "project.hpp"
namespace msf {
enum SmfResult { MidiOk, BadHeader, BadTrack, BadData, Complex, TooLong, TooFull, NoMusic,
                 WrongFormat, TooManyTempos, MidiIo, NoFilename, MidiExists };
inline const char* smfResult(SmfResult e) {
    static const char* const text[]={"OK","BAD MIDI HEADER","BAD MIDI TRACK","INVALID MIDI DATA",
        "OVER 4 PARTS / SELECT CHANNEL","SONG TOO LONG","TOO MANY EVENTS","NO CHANNEL DATA",
        "UNSUPPORTED FORMAT","TEMPO MAP FULL","FILE ERROR","NO MIDI FILE","NAME IN USE"};
    return text[e];
}
inline u32 big(const u8* b) {
    return (u32(b[0])<<24)|(u32(b[1])<<16)|(u32(b[2])<<8)|b[3];
}
inline u32 big16(const u8* b) { return u32(b[0])*256+b[1]; }
enum { SmfHeader=0x4d546864, SmfTrack=0x4d54726b };
struct TempoChange {
    u32 tick,us,at,units;
};
// Split the product at the PPQ boundary so that even 32767 PPQN works
// without 64-bit division in the freestanding build.
struct TempoMap {
    TempoChange changes[256];
    u32 divider,count;
    bool smpte,drop;
    void init(unsigned division) {
        count=1; changes[0]=TempoChange{0,500000,0,Beat};
        smpte=(division&0x8000)!=0; drop=false;
        divider=division;
        if (smpte) {
            unsigned rate=256-(division>>8);
            drop=rate==29;
            if (drop) rate=30;
            divider=rate==24 || rate==25 || rate==30 ? rate*(division&255) : 0;
        }
    }
    bool add(u32 tick,u32 us) {
        if (smpte && tick) return true;
        unsigned n=0;
        while (n<count && changes[n].tick<tick) ++n;
        if (n<count && changes[n].tick==tick) { changes[n].us=us; return true; }
        if (count>=256) return false;
        for (unsigned j=count;j>n;--j) changes[j]=changes[j-1];
        changes[n]=TempoChange{tick,us,0,0}; ++count;
        return true;
    }
    u32 convert(u32 tick) const {
        unsigned lo=0,hi=count;
        while (lo+1<hi) {
            unsigned mid=(lo+hi)>>1;
            if (changes[mid].tick<=tick) lo=mid; else hi=mid;
        }
        const TempoChange& c=changes[lo];
        u32 tail=0,quarters=divrem(tick-c.tick,divider,tail);
        if (!c.units || quarters>quotient(LastTime,c.units)) return LastTime+1;
        u32 rem=0,q=divrem(c.units,divider,rem);
        return c.at+quarters*c.units+tail*q+quotient(tail*rem+divider/2,divider);
    }
    bool resolve(Project& p,unsigned fixedBpm=0) {
        if (!divider || !changes[0].us) return false;
        p.bpm=fixedBpm ? fixedBpm : limit(quotient(60000000u+changes[0].us/2,changes[0].us),30,300);
        unsigned total=count;
        for (unsigned i=0;i<total;++i) {
            TempoChange& c=changes[i];
            count=i;
            c.at=i?convert(c.tick):0;
            if (c.at>LastTime) return false;
            if (smpte) c.units=p.bpm*(drop?2002u:2000u);
            else {
                u32 rem=0,q=divrem(c.us,500,rem);
                c.units=q*p.bpm+quotient(rem*p.bpm+250,500);
                if (!c.units) return false;
            }
        }
        count=total;
        return true;
    }
};
struct MidiReader {
    const u8* bytes;
    u32 size,at,stop,format,tracks,first,channel;
    u32 part[Tracks],ends[Tracks];
    Capture rec[Tracks];
    TempoMap tempo;
    unsigned parts,repaired;
    bool ignored;
    SmfResult error;
    bool fail(SmfResult code) { error=code; return false; }
    bool vlq(u32& value) {
        value=0;
        for (int i=0;i<4 && at<stop;++i) {
            u8 b=bytes[at++];
            value=(value<<7)|(b&127);
            if (!(b&128)) return true;
        }
        return fail(BadData);
    }
    int assign(Project& p,unsigned track,unsigned ch,int hint) {
        const u32 key=channel?ch:(track<<4)|ch;
        int free=-1;
        for (int i=0;i<Tracks;++i) {
            if (part[i]==key) return i;
            if (part[i]==~0u && free<0) free=i;
        }
        if (free<0) return -1;
        if (!channel && hint>=0 && hint<Tracks && part[hint]==~0u) free=hint;
        ++parts; part[free]=key;
        Track& t=p.tracks[free];
        t.channel=t.input=ch; t.source=TakeOnly;
        return free;
    }
    bool scan(Project& p,bool music) {
        at=first;
        for (unsigned track=0;track<tracks;++track) {
            if (size-at<8 || big(bytes+at)!=SmfTrack) return fail(BadTrack);
            u32 length=big(bytes+at+4); at+=8;
            if (length>size-at) return fail(BadTrack);
            stop=at+length;
            bool ended=false;
            u8 running=0;
            u32 tick=0,mask=0;
            int hint=-1;
            while (at<stop) {
                u32 delta;
                if (!vlq(delta) || at>=stop) return fail(BadData);
                if (delta>~0u-tick) return fail(TooLong);
                tick+=delta;
                u8 status=bytes[at];
                if (status&128) {
                    ++at;
                    running=status<0xf0?status:0;
                } else {
                    if (!running) return fail(BadData);
                    status=running;
                }
                if (status>=0xf0) {
                    if (status!=0xff && status!=0xf0 && status!=0xf7) return fail(BadData);
                    if (status==0xff && at>=stop) return fail(BadData);
                    const int tag=status==0xff?int(bytes[at++]):-1;
                    u32 n;
                    if (!vlq(n) || n>stop-at) return fail(BadData);
                    if (tag==0x2f) {
                        if (n || at!=stop) return fail(BadTrack);
                        ended=true;
                        break;
                    }
                    if (tag!=0x51 && tag!=0x03 && tag!=0x58) ignored=true;
                    if (tag==0x58 && (n<2 || bytes[at]!=4 || bytes[at+1]!=2)) ignored=true;
                    if (tag==0x51 && !music) {
                        if (n!=3) return fail(BadData);
                        u32 us=(big16(bytes+at)<<8)|bytes[at+2];
                        if (!us) return fail(BadData);
                        if (!tempo.add(tick,us)) return fail(TooManyTempos);
                    }
                    if (tag==3 && n==6 && big(bytes+at)==0x4d534620 && bytes[at+4]=='T' &&
                        bytes[at+5]>='1' && bytes[at+5]<='4') hint=bytes[at+5]-'1';
                    at+=n;
                    continue;
                }
                u8 type=status&0xf0;
                unsigned n=type==0xc0 || type==0xd0 ? 1:2;
                if (n>stop-at) return fail(BadData);
                u8 a=bytes[at++],b=n==2?bytes[at++]:0;
                if (a>127 || b>127) return fail(BadData);
                const unsigned ch=status&15;
                if (!music || (channel && channel!=ch+1)) continue;
                u32 time=tempo.convert(tick);
                if (time>LastTime) return fail(TooLong);
                int i=assign(p,track,ch,hint);
                if (i<0) return fail(Complex);
                mask|=1u<<i;
                if (type==0x90 && !b) type=0x80;
                if (!rec[i].write(p.tracks[i].take,Point{time,type,a,b,0},0)) {
                    if (rec[i].full) return fail(TooFull);
                    ++repaired;
                }
            }
            if (!ended) return fail(BadTrack);
            if (music && mask) {
                u32 end=tempo.convert(tick);
                if (end>LastTime) return fail(TooLong);
                for (int i=0;i<Tracks;++i) if ((mask&(1u<<i)) && end>ends[i]) ends[i]=end;
            }
        }
        return at==size || fail(BadTrack);
    }
    SmfResult read(const u8* file,u32 n,Project& p,int filter=0,int fixedBpm=0) {
        if (n<14 || big(file)!=SmfHeader) return BadHeader;
        const u32 head=big(file+4);
        if (head<6 || head>n-8) return BadHeader;
        format=big16(file+8); tracks=big16(file+10);
        if (format>1) return WrongFormat;
        if (!tracks || tracks>256 || (!format && tracks!=1) || filter<0 || filter>16) return BadHeader;
        tempo.init(big16(file+12));
        if (!tempo.divider) return BadHeader;
        bytes=file; size=n; first=8+head; channel=filter; parts=repaired=0; ignored=false; error=MidiOk;
        if (!scan(p,false)) return error;
        p.init();
        p.engines=TakeOnly;
        if (!tempo.resolve(p,fixedBpm)) return TooLong;
        for (int i=0;i<Tracks;++i) {
            part[i]=~0u; ends[i]=0; rec[i].begin();
            p.tracks[i].arm=0; p.tracks[i].source=NoSource;
        }
        if (!scan(p,true)) return error;
        bool any=false;
        for (int i=0;i<Tracks;++i) if (part[i]!=~0u) {
            repaired+=rec[i].owed;
            rec[i].finish(p.tracks[i].take,ends[i]);
            if (p.tracks[i].take.count) {
                if (!any) p.tracks[i].arm=1;
                any=true;
            }
        }
        return any?MidiOk:NoMusic;
    }
};
} // namespace msf
