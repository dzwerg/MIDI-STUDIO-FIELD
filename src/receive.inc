// USB boundary based on the RUN4 FIELD v4 parser ABI, MIT.
// This function runs on the USB interrupt. No rendering, disk or MIDI output.
#ifdef MSF_TEST
static bool rxInstalled() { return test::rx; }
static void passUsb(unsigned port,const void* p,int n) { test::passUsb(port,p,n); }
#else
extern "C" const unsigned char msf_room[20] OP1F_NAMED("msf_usb_stock");
static bool rxInstalled() {
    // When the conditional site is left to RUN4, our jump-back slot stays zero.
    const volatile u8* room=msf_room;
    for (unsigned i=10;i<18;++i) if (room[i]) return true;
    return false;
}
static void passUsb(unsigned port,const void* p,int n) {
    typedef void (*Parser)(unsigned,const void*,int);
    reinterpret_cast<Parser>(msf_room)(port,p,n);
}
#endif
extern "C" void msf_usb_filter(unsigned,const u32*,int) OP1F_NAMED("msf_usb_filter");
extern "C" void msf_usb_filter(unsigned port,const u32* data,int bytes) {
    if (!device.active || device.closing || !data ||
        bytes<=0 || bytes>512 || (bytes&3)) {
        passUsb(port,data,bytes);
        return;
    }
    // The OS passes an opaque source ID to this USB-MIDI callback. Preserve
    // it for every packet we return, including host and device mode SysEx.
    int first=0;
    for (int i=0;i<bytes/4;++i) {
        const u32 word=data[i];
        const u8 status=word>>8, cin=word&15, d1=word>>16, d2=word>>24;
        bool channel=status>=0x80 && status<0xf0 && cin==status>>4 &&
                     d1<128 && (cin==12 || cin==13 || d2<128);
        bool sync=cin==15 && (status==0xf8 || status==0xfa || status==0xfb || status==0xfc);
        if ((word&0xf0) || (!channel && !sync)) continue;
        if (first<i) passUsb(port,data+first,(i-first)*4);
        first=i+1;
        const Event e={device.tick, int(d1)|(int(d2&127)<<8), Midi,status,0,0};
        enqueue(e);
    }
    if (first<bytes/4) passUsb(port,data+first,bytes-first*4);
}

// OS-delivered channels (including non-USB transports). Channel filtering by
// the OS happens before this site. No realtime, SysEx or device I/O here.
#ifdef MSF_TEST
static bool dispatcherInstalled() { return test::dispatcher; }
static void passChannel(const u8* m) { ++test::passed; test::passedStatus=m?m[0]:0; }
#else
extern "C" const unsigned char msf_dispatch_room[16] OP1F_NAMED("msf_dispatch_stock");
static bool dispatcherInstalled() {
    const volatile u8* room=msf_dispatch_room;
    for (unsigned i=8;i<16;++i) if (room[i]) return true;
    return false;
}
static void passChannel(const u8* m) {
    typedef void (*Dispatch)(const u8*);
    reinterpret_cast<Dispatch>(msf_dispatch_room)(m);
}
#endif
extern "C" void msf_channel_filter(const u8*) OP1F_NAMED("msf_channel_filter");
extern "C" void msf_channel_filter(const u8* m) {
    if (!device.active || device.closing || !m || m[0]<0x80 || m[0]>=0xf0 || m[1]>=128) {
        passChannel(m);
        return;
    }
    const u8 type=m[0]&0xf0;
    const u8 b=type==0xc0 || type==0xd0 ? 0 : m[2];
    if (b>127) { passChannel(m); return; }
    Event item={device.tick,int(m[1])|(int(b)<<8),Midi,m[0],1,0};
    enqueue(item);
}
