// SPDX-License-Identifier: MIT
#pragma once
#include "types.hpp"
namespace msf {
// Called from the display thread. The target and the test harness supply these.
bool fieldReady();
bool fieldWrite(u8 status,u8 pitch,u8 velocity);

inline u32 packet(u8 status, u8 d1 = 0, u8 d2 = 0) {
    const unsigned cin = status >= 0xf8 ? 15u : unsigned(status) >> 4;
    return cin | (u32(status) << 8) | (u32(d1 & 127) << 16) | (u32(d2 & 127) << 24);
}
struct Voice {
    u8 pitch, dest;  // 0 is free, 1..32 store bus and channel at attack
};
// One credit per recently emitted matching packet. Never absorb clock or
// transport. Hash collisions evict old credits, never match other messages.
struct Echo {
    enum { Slots=1024, Window=48 };
    struct Slot { u32 word,time,count; } slots[Slots];
    static u32 key(u32 word) {
        u8 status=word>>8;
        if ((status&0xf0)==0x80 || ((status&0xf0)==0x90 && !(word>>24)))
            return packet(0x80|(status&15),word>>16,0);
        return word;
    }
    Slot& slot(u32 word) { return slots[((word>>8)*2654435761u)>>22]; }
    void remember(u32 value,u32 now) {
        u32 word=key(value);
        Slot& s=slot(word);
        s.count=s.word==word && now-s.time<=Window ? minU(s.count+1,255) : 1;
        s.word=word; s.time=now;
    }
    bool take(u32 value,u32 now) {
        u32 word=key(value);
        Slot& s=slot(word);
        if (!s.count || s.word!=word || (now-s.time>Window && due(now,s.time))) return false;
        --s.count;
        return true;
    }
};
struct Port {
    enum { Capacity = 4096 };
    u32 data[Capacity];
    u32 head, tail, used, pending, parked[4], draining, dropped;
    Link link;
    u16 refs[16][128];
    bool fault, online, field, protect;
    u32 now, sent, last, lastAt;
    u8 command;
    Echo echo;
    u32 nativeOn[16][4];
    bool ready() const { return field ? fieldReady() : usbReady(link); }
    void bind(Link target,bool allowed) {
        if (link!=target) {
            parked[link]=pending;
            pending=parked[target]; parked[target]=0;
            link=target; command=0;
            clear(echo);
        }
        online=allowed;
    }
    void delivered(u32 word) {
        ++sent;
        last=word; lastAt=now;
        u8 s=word>>8;
        if (s==0xfa || s==0xfb || s==0xfc) command=s;
        if (protect && u8(word>>8)<0xf0) echo.remember(word,now);
    }

    bool send(u8 status, u8 a = 0, u8 b = 0) {
        if (!online || fault) return false;
        if (field && (status<0x80 || status>=0xa0)) return false;
        if (head-tail >= Capacity) { fault = true; ++dropped; return false; }
        if (status < 0xf0) used |= 1u << (status & 15);
        data[head++ & (Capacity - 1)] = packet(status,a,b);
        return true;
    }
    void cc(unsigned ch, unsigned n, unsigned v) { send(0xb0 | ch,n,v); }
    void off(Voice& voice, u8 release = 64) {
        if (!voice.dest) return;
        const unsigned ch = voice.dest - 1, p = voice.pitch;
        voice.dest = 0;
        if (refs[ch][p] && --refs[ch][p] == 0) send(u8(0x80 | ch),p,release);
    }
    void on(Voice& v, unsigned ch, int pitch, int velocity) {
        off(v);
        if (!online || fault || ch >= 16 || pitch < 0 || pitch > 127) return;
        u16& count = refs[ch][pitch];
        if (!count && !send(u8(0x90 | ch),pitch,limit(velocity,1,127))) return;
        if (count < 65535) { ++count; v.dest = ch+1; v.pitch = u8(pitch); }
    }
    void resetChannel(unsigned ch) {
        cc(ch,64,0);
        cc(ch,123,0);
        cc(ch,120,0);
        send(0xe0 | ch,0,64);
        cc(ch,1,0);
    }
    void panic() {
        if (!online || fault) {
            tail = head;
            pending |= used|draining;
            if (command==0xfa || command==0xfb) pending|=1u<<16;
            draining=0;
            clear(refs);
        } else {
            for (unsigned c=0; c<16; ++c) if (used & (1u<<c)) {
                for (unsigned n=0; n<128; ++n) if (refs[c][n]) {
                    send(0x80 | c,n,64);
                    refs[c][n] = 0;
                }
                resetChannel(c);
            }
            draining|=used;
            if (fault) {
                // The reset batch itself overflowed, possibly discarding STOP.
                pending |= draining;
                if (command==0xfa || command==0xfb) pending|=1u<<16;
                draining=0;
                tail=head;
            }
        }
        used = 0;
        fault = false;
    }
    void recover() {
        if (!online || !pending) return;
        const u32 lost = pending;
        pending = 0;
        if (lost & (1u<<16)) send(0xfc);
        for (unsigned c=0; c<16; ++c) if (lost & (1u<<c)) {
            if (!field) resetChannel(c);
            else for (unsigned p=0;p<128;++p)
                if (nativeOn[c][p>>5] & (1u<<(p&31))) send(0x80|c,p,64);
        }
    }
    void pump() {
        if (!online) return;
        if (field) {
            for (int i=0;i<256 && head!=tail;++i) {
                u32 word=data[tail&(Capacity-1)];
                u8 status=word>>8, p=word>>16;
                if (!fieldWrite(status,p,word>>24)) return;
                u32& bits=nativeOn[status&15][p>>5];
                if (status>=0x90) bits|=1u<<(p&31);
                else bits&=~(1u<<(p&31));
                delivered(word);
                ++tail;
            }
            return;
        }
        for (int i = 0; i < 16 && head != tail; ++i) {
            const unsigned at = tail & (Capacity-1);
            const unsigned count = minU(128,minU(head-tail, Capacity-at));
            if (!usbWrite(link,data + at,count)) break;
            for (unsigned j=0;j<count;++j) delivered(data[at+j]);
            tail += count;
        }
    }
    void flush() {
        if (fault) return;
        pump();
        if (tail==head) draining=0;
    }
};
// Address 0..15 targets the main endpoint, 16..31 the independent second
// host ring. A voice always releases through the bus captured at attack.
struct Output : Port {
    Port second;
    // Each pedal source owns a bit per destination. A shared channel only
    // receives pedal-up once the last live, thru, pattern or take owner lifts.
    u8 pedalOwners[Addresses];
    void pedal(u32& owner,unsigned addr,u8 value) {
        const u32 bit=1u<<addr;
        const bool held=(owner&bit)!=0;
        u8& count=pedalOwners[addr];
        if (value>=64) {
            if (!held) { owner|=bit; ++count; }
        } else {
            if (held) { owner&=~bit; if (count) --count; }
            if (count) return;
        }
        cc(addr,64,value);
    }
    void lift(u32& owner) {
        for (int c=0;owner && c<Addresses;++c)
            if (owner&(1u<<c)) pedal(owner,c,0);
    }
    u8 sync;
    Port& bus(unsigned addr) { return addr>=16?second:*static_cast<Port*>(this); }
    bool queued() const { return head!=tail || second.head!=second.tail; }
    bool failed() const { return fault || second.fault; }
    bool poll(bool allowed) {
        const Link next=field?OsNotes:primaryUsb();
        bool mainReady=allowed && (field?fieldReady():usbReady(next));
        bool extraReady=allowed && !field && usbReady(Host2);
        bool lost=online && (next!=link || !mainReady);
        bool lostExtra=second.online && !extraReady;
        bool affected=(lost && (used || draining || head!=tail || (sync&1))) ||
                      (lostExtra && (second.used || second.draining || second.head!=second.tail || (sync&2)));
        if (lost) { online=false; Port::panic(); }
        if (lostExtra) { second.online=false; second.panic(); }
        if (!lost) bind(next,mainReady);
        if (!lostExtra) second.bind(Host2,extraReady);
        return affected;
    }
    void on(Voice& voice,unsigned addr,int pitch,int velocity) {
        off(voice);
        if (addr>=Addresses) return;
        bus(addr).on(voice,addr&15,pitch,velocity);
        if (voice.dest && addr>=16) voice.dest+=16;
    }
    void off(Voice& voice,u8 release=64) {
        if (!voice.dest) return;
        if (voice.dest>16) { voice.dest-=16; second.off(voice,release); }
        else Port::off(voice,release);
    }
    void message(u8 type,unsigned addr,u8 a,u8 b) {
        if (addr<Addresses) bus(addr).send(type|(addr&15),a,b);
    }
    void cc(unsigned addr,unsigned n,unsigned value) { message(0xb0,addr,n,value); }
    void realtime(u8 status) {
        if (sync&1) Port::send(status);
        if (sync&2) second.send(status);
    }
    bool echoed(u32 word,u32 stamp) {
        return protect && (echo.take(word,stamp) || second.echo.take(word,stamp));
    }
    void panic() { clear(pedalOwners); Port::panic(); second.panic(); }
    void recover() { Port::recover(); second.recover(); }
    void flush() {
        second.now=now;
        second.protect=protect;
        Port::flush(); second.flush();
    }
};
} // namespace msf
