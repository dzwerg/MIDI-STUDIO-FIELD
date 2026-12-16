// SPDX-License-Identifier: MIT
// Page lifecycle and panel mapping adapted from RUN4 FIELD, MIT.
// This pack owns its music and screen. It has no remote session or SDK.
#include "platform.hpp"
#include "display.hpp"

namespace msf {
static const Op1fCard* const card = &op1f_card_midi_studio;
static Studio studio;
static Display display;
struct Device {
    enum { Capacity=1024 };
    Event input[Capacity];
    volatile u32 read, write, lost;
    volatile u32 active, opening, closing, foreign, shift, mods, hideBlue, usedKnobs;
    volatile u32 tick, fraction, blockSeen;
    u32 closeBy, dropped, pendingFrames, init, visible;
};
static Device device;

static void enqueue(const Event& e) {
    unsigned mask = op1f_mask();
    const unsigned at = device.write;
    if (at-device.read < Device::Capacity) {
        device.input[at & (Device::Capacity-1)] = e;
        asm volatile("" ::: "memory");
        device.write = at + 1;
    } else ++device.lost;
    op1f_unmask(mask);
}
#include "receive.inc"
static void discard() {
    unsigned mask = op1f_mask();
    device.read = device.write;
    device.dropped = device.lost;
    op1f_unmask(mask);
}

static int capture(const Op1fInput& e) {
    const bool down = e.what == OP1F_DOWN || e.what == OP1F_DOWN_SHIFT;
    const bool turn = e.what == OP1F_TURN;
    const bool mine = e.mine || device.opening || device.closing;
    const unsigned k = e.key;
    if (!turn && k == Shift) {
        if (!down) device.shift = 0;
        if (!mine) return 0;
        if (down) device.shift = 1;
        else if (!device.closing) enqueue(Event{device.tick,0,Up,Shift,0,0});
        return 1;
    }
    const bool shift = device.shift || e.shift || e.what == OP1F_DOWN_SHIFT;
    if (!turn && down && k>=Press && k<Press+4)
        device.usedKnobs &= ~(1u<<(k-Press));
    if (mine && (turn || (down && k>=T1 && k<=T4))) device.usedKnobs|=device.mods;
    if (mine && !turn && k>=Click && k<Click+4 && (device.usedKnobs&(1u<<(k-Click)))) {
        if (!down) device.usedKnobs&=~(1u<<(k-Click));
        return 1;
    }
    if (!turn && k == Press) {
        if (down) {
            device.hideBlue = 0;
            if (mine || (shift && !device.foreign)) device.mods |= 1;
        } else device.mods &= ~1u;
        if (!mine) return down && shift && !device.foreign ? OP1F_SEEN : 0;
    }
    if (!turn && k == Click && device.hideBlue) {
        if (!down) device.hideBlue = 0;
        return 1;
    }
    if (!device.foreign && shift && (device.mods & 1) && !turn) {
        if (k == Press+3) return 1;
        if (k == Click+3 && down) {
            device.hideBlue = 1;
            if (e.mine && !device.closing) {
                device.closing = 1;
                op1f_page_close(card);
            } else if (!mine && op1f_page_show(card,0,0)) device.opening = 1;
            return 1;
        }
    }
    if (!mine) return 0;
    if (device.closing) return 1;
    if (!turn && k > Press && k < Press+4) {
        if (down) device.mods |= 1u << (k-Press);
        else device.mods &= ~(1u << (k-Press));
    }
    if (k > 64 || (turn && k >= 4)) return 1;
    int strength = e.record ? int(e.record[1]) : 100;
    Event item = {device.tick,turn ? e.turn : down ? limit(strength,1,127) : 0,
                  u8(turn ? Turn : down ? Down : Up),u8(k),u8(device.mods),u8(shift)};
    enqueue(item);
    return 1;
}

static void frame(const Op1fFrame& f) {
    if (!device.init) { studio.init(); device.init = 1; }
    device.foreign = f.disk || (f.page && f.page != card);
    const bool visible = f.page == card && !f.disk && f.canvas && op1f_stage(card,0);
    if (!device.blockSeen) device.tick = f.ms;
    const u32 now = device.tick;
    if (device.opening && (visible || ++device.pendingFrames > 4 || device.foreign)) {
        device.opening = 0;
        device.pendingFrames = 0;
        if (!visible) discard();
    }
    if (!visible && !device.visible && !device.closing && !studio.out.queued()) {
        if (f.page == card) op1f_page_close(card);
        return;
    }
    studio.inputAvailable=rxInstalled();
    studio.osAvailable=dispatcherInstalled();
    if (studio.out.poll(!f.disk)) {
        studio.stop(false,true);
        discard();
        studio.toast("MIDI LOST");
    }
    if (!visible) {
        device.active = 0;
        if (device.visible || device.closing) {
            studio.leave();
            discard();
            device.mods = device.shift = device.usedKnobs = 0;
            device.visible = device.closing = 0;
            device.closeBy = f.ms + 1600;
        }
        if (f.page == card) op1f_page_close(card);
        if (due(f.ms,device.closeBy) && studio.out.queued()) {
            studio.out.fault = studio.out.second.fault = true;
            studio.out.panic();
        }
        studio.out.flush();
        return;
    }
    if (!device.visible) {
        device.visible = 1;
        device.active = 1;
        studio.now = now;
        studio.message.n=0;
    }
    if (device.closing) { studio.out.flush(); return; }
    studio.out.now=now;
    studio.out.recover();
    if (device.dropped != device.lost || studio.out.failed()) {
        studio.stop(false,true);
        discard();
        studio.toast("OVERFLOW / PANIC");
    }
    const u32 end = device.write;
    while (device.read != end) {
        u32 at = device.read;
        asm volatile("" ::: "memory");
        const Event e = device.input[at & (Device::Capacity-1)];
        asm volatile("" ::: "memory");
        device.read = at + 1;
        studio.event(e);
    }
    studio.tickTo(now,true);
    studio.out.flush();
    studio.projectView();
    display.shift=device.shift || f.shift;
    display.draw(f.canvas,studio);
}
} // namespace msf

extern "C" int msf_input(const Op1fInput* e) { return msf::capture(*e); }
extern "C" void msf_frame(const Op1fFrame* f) { msf::frame(*f); }
extern "C" void msf_block(const Op1fBlock* b) {
    using namespace msf;
    // 44.1 kHz. A bounded time source for the key callback, independent of tape.
    unsigned fraction = device.fraction + b->frames*1000u;
    if (fraction >= 44100u) { ++device.tick; fraction -= 44100u; }
    if (fraction >= 44100u) { ++device.tick; fraction -= 44100u; }
    device.fraction = fraction;
    device.blockSeen = 1;
    if (!device.active) return;
    for (unsigned i=0; i<b->frames; ++i) b->left[i] = b->right[i] = 0;
}
