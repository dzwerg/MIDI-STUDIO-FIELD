// SPDX-License-Identifier: MIT
#pragma once
namespace msf {
typedef unsigned char u8;
typedef signed char i8;
typedef unsigned short u16;
typedef short i16;
typedef unsigned int u32;
static_assert(sizeof(u32) == 4 && sizeof(u16) == 2, "32-bit words required");
enum { Tracks = 4, Keys = 24, Voices = 16, Steps = 64, Addresses=32 };
enum Link { UsbDevice, Host1, Host2, OsNotes };
static const char Version[] = "1.0.0-a13";
inline int limit(int x, int lo, int hi) { return x < lo ? lo : x > hi ? hi : x; }
inline unsigned minU(unsigned a, unsigned b) { return a < b ? a : b; }
inline bool due(u32 now, u32 when) { return int(now - when) >= 0; }
template<class T> void clear(T& obj) {
    u8* b = reinterpret_cast<u8*>(&obj);
    for (unsigned i = 0; i < sizeof(T); ++i) b[i] = 0;
}
inline u32 divrem(u32 n, u32 d, u32& rem) {
    if (!d) { rem = 0; return 0; }
    u32 bit = 1, q = 0;
    while (d <= (n >> 1)) { d <<= 1; bit <<= 1; }
    while (bit) {
        if (n >= d) { n -= d; q |= bit; }
        d >>= 1; bit >>= 1;
    }
    rem = n;
    return q;
}
inline u32 quotient(u32 n, u32 d) { u32 r; return divrem(n, d, r); }
inline u32 modulo(u32 n, u32 d) { u32 r; divrem(n, d, r); return r; }

enum PlayMode { Poly, Mono, Drums };
enum Key {
    Help = 0, Tempo, Synth, Drum, Tape, Mixer, T1, T2, T3, T4, Lift, Drop, Cut,
    Seq = 21, Rec = 33, Play, Stop, Left, Right, Shift, Mic = 43, Com,
    Click = 54, Press = 61
};
enum Action { Down, Up, Turn, Midi };
struct Event {
    u32 ms;
    int value;
    u8 kind, key, mods, shift;
};
// Non-linear key matrix, confirmed against RUN4 FIELD controller.cpp (MIT).
inline int pitchIndex(unsigned key) {
    static const u8 scan[Keys] = {39,13,40,14,41,15,42,28,32,29,22,30,
                                  31,23,48,24,49,25,50,51,26,52,27,53};
    for (int i = 0; i < Keys; ++i) if (key == scan[i]) return i;
    return -1;
}
inline int soundIndex(unsigned key) {
    if (key >= 45 && key <= 47) return int(key) - 45;
    return key >= 16 && key <= 20 ? int(key) - 13 : -1;
}

struct Text {
    char data[48];
    unsigned n;
    Text& start(const char* s = "") { n = 0; return add(s); }
    Text& ch(char c) {
        if (n + 1 < sizeof data) data[n++] = c;
        data[n] = 0;
        return *this;
    }
    Text& add(const char* s) { while (*s) ch(*s++); data[n] = 0; return *this; }
    Text& num(int v, unsigned digits = 1) {
        u32 value = v < 0 ? 0u - u32(v) : u32(v);
        if (v < 0) ch('-');
        char buf[10];
        unsigned count = 0;
        do { buf[count++] = char('0' + value % 10); value /= 10; }
        while (value && count < 10);
        for (unsigned i = count; i < minU(10,digits); ++i) ch('0');
        while (count) ch(buf[--count]);
        return *this;
    }
};
} // namespace msf
