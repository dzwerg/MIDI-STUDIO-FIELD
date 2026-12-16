// SPDX-License-Identifier: MIT
#pragma once
#include "types.hpp"
namespace msf {
// Called from the display thread. The target and the test harness supply these.
bool usbReady();
bool usbWrite(const u32* packets, unsigned count);

inline u32 packet(u8 status, u8 d1 = 0, u8 d2 = 0) {
    const unsigned cin = status >= 0xf8 ? 15u : unsigned(status) >> 4;
    return cin | (u32(status) << 8) | (u32(d1 & 127) << 16) | (u32(d2 & 127) << 24);
}
struct Voice {
    u8 pitch, dest;  // 0 is free, 1..16 are the channels recorded at attack
};
struct Output {
    enum { Capacity = 4096 };
    u32 data[Capacity];
    u32 head, tail, used, pending, dropped;
    u16 refs[16][128];
    bool fault, online;

    bool send(u8 status, u8 a = 0, u8 b = 0) {
        if (!online || fault) return false;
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
            pending |= used;
            clear(refs);
        } else {
            for (unsigned c=0; c<16; ++c) if (used & (1u<<c)) {
                for (unsigned n=0; n<128; ++n) if (refs[c][n]) {
                    send(0x80 | c,n,64);
                    refs[c][n] = 0;
                }
                resetChannel(c);
            }
            if (fault) { pending |= used; tail = head; }
        }
        used = 0;
        fault = false;
    }
    void recover() {
        if (!online || !pending) return;
        const u32 lost = pending;
        pending = 0;
        for (unsigned c=0; c<16; ++c) if (lost & (1u<<c)) resetChannel(c);
    }
    void flush() {
        if (!online) return;
        for (int i = 0; i < 16 && head != tail; ++i) {
            const unsigned at = tail & (Capacity-1);
            const unsigned count = minU(128,minU(head-tail, Capacity-at));
            if (!usbWrite(data + at,count)) break;
            tail += count;
        }
    }
};
} // namespace msf
