// SPDX-License-Identifier: MIT
#pragma once
namespace msf {
// OS 1.7.3+0, smx_usb. Host rings are distinct. Never write into a ring
// ourselves. The same OS submission routine selects its endpoint by mode.
inline u32 usbRing(unsigned id) {
    return id==UsbDevice ? 0x849a947cu : 0x849b1498u+(id-Host1)*0x801cu;
}
inline Link primaryUsb() { return word(0x8401bd68u)==2?Host1:UsbDevice; }
inline bool usbReady(unsigned id) {
    if (id==UsbDevice) return word(0x8401bd68u)==1 && word(0x84009cd8u)!=0;
    if (id!=Host1 && id!=Host2) return false;
    if (word(0x8401bd68u)!=2) return false;
    const unsigned ring=usbRing(id);
    return (word(ring+0x8018)&255)!=0 && word(ring+12)==0x8c09b1dcu;
}
inline bool usbWrite(unsigned id,const u32* packets,unsigned count) {
    if (!count || count>128 || !usbReady(id)) return false;
    const u32 ring=usbRing(id);
    u32 put=word(ring+0x8014);
    const u32 available=word(ring+4)+8192u-put;
    if (available>8192 || count+512>=available) return false;
    submitUsb(id==Host2?1:0,packets,count);
    // The host stack can reject a transfer during unplug. Do not lose the batch.
    return word(ring+0x8014)-put>=count;
}
} // namespace msf
