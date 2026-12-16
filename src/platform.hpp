// SPDX-License-Identifier: MIT
// USB device adapter derived from RUN4 FIELD src/platform.cpp, copyright
// (c) 2026 RUN4 FIELD contributors. See licenses/RUN4-FIELD-MIT.txt.
#pragma once
#include "types.hpp"
#ifdef MSF_TEST
#include "mock_base.hpp"
#else
#include "build_r6e_card.h"
namespace msf {
static inline unsigned word(unsigned at) {
    return *reinterpret_cast<const volatile unsigned*>(at);
}
// OS 1.7.3. MIDI output only, independent of synth/drum dispatch.
// Signatures and 0-based channel derived from the MIT MIDItracks v58 pack.
bool fieldReady() { return word(0x848e0e94u)!=0; }
bool fieldWrite(u8 status,u8 pitch,u8 velocity) {
    const unsigned router=word(0x848e0e94u), target=0x84ca9730u;
    if (!router || pitch>127 || velocity>127) return false;
    typedef void (*On)(unsigned,unsigned,unsigned,unsigned,unsigned);
    typedef void (*Off)(unsigned,unsigned,unsigned,unsigned);
    if ((status&0xf0)==0x90 && velocity)
        reinterpret_cast<On>(0x8fc8be60u)(router,status&15,pitch,velocity,target);
    else if ((status&0xf0)==0x80)
        reinterpret_cast<Off>(0x8fc8beb8u)(router,status&15,pitch,target);
    else return false;
    return true;
}
bool usbReady() { return word(0x8401bd68u) == 1 && word(0x84009cd8u) != 0; }
bool usbWrite(const u32* packets, unsigned count) {
    if (!usbReady() || !count || count > 128) return false;
    const unsigned ring = 0x849a947cu;
    const unsigned free = word(ring + 4) + 8192u - word(ring + 0x8014);
    if (free > 8192 || count + 512 >= free) return false;
    typedef void (*Send)(int,const void*,unsigned);
    reinterpret_cast<Send>(0x8d4e5cb8u)(0,packets,count*4);
    return true;
}
} // namespace msf
#endif
extern "C" const Op1fCard op1f_card_midi_studio OP1F_NAMED("op1f_card_midi_studio");
extern "C" void msf_frame(const Op1fFrame*) OP1F_NAMED("msf_frame");
extern "C" int msf_input(const Op1fInput*) OP1F_NAMED("msf_input");
extern "C" void msf_block(const Op1fBlock*) OP1F_NAMED("msf_block");
