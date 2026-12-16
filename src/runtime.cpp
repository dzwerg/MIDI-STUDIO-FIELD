// SPDX-License-Identifier: MIT
// C++ aggregate operations on the freestanding Blackfin target.
#include "types.hpp"
extern "C" void* memcpy(void* dst, const void* src, __SIZE_TYPE__ len) {
    msf::u8* d = static_cast<msf::u8*>(dst);
    const msf::u8* s = static_cast<const msf::u8*>(src);
    while (len--) *d++ = *s++;
    return dst;
}
extern "C" void* memset(void* dst, int c, __SIZE_TYPE__ len) {
    msf::u8* d = static_cast<msf::u8*>(dst);
    while (len--) *d++ = static_cast<msf::u8>(c);
    return dst;
}
extern "C" unsigned __udivsi3(unsigned a, unsigned b) { return msf::quotient(a,b); }
extern "C" unsigned __umodsi3(unsigned a, unsigned b) { return msf::modulo(a,b); }
static unsigned mag(int a) { return a < 0 ? 0u - unsigned(a) : unsigned(a); }
extern "C" int __divsi3(int a, int b) {
    unsigned v = msf::quotient(mag(a),mag(b));
    return int((a < 0) != (b < 0) ? 0u-v : v);
}
extern "C" int __modsi3(int a, int b) {
    unsigned v = msf::modulo(mag(a),mag(b));
    return int(a < 0 ? 0u-v : v);
}
