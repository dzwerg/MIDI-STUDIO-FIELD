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
