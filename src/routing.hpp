// SPDX-License-Identifier: MIT
#pragma once
#include "take.hpp"
namespace msf {
enum InputChannel { Omni=16, Disabled=17 };
enum RouteTab { Channels, Controllers, Keyboard, Monitor };
struct Route {
    u8 thru, layer, local, low, high, inLink;
    u8 source[4];
    void init() {
        thru=layer=low=inLink=0;
        local=1; high=Keys-1;
        for (int j=0;j<4;++j) source[j]=128;
    }
    bool plays(unsigned k,bool selected) const {
        return local && (selected || layer) && k>=low && k<=high;
    }
};
struct InputVoices {
    // OMNI keeps identical notes from different source channels independent.
    Voice notes[32][128];
    u8 depth[32][128];
    u32 pedals, bends, sources;
    void release(Output& out) {
        for (int c=0;sources && c<32;++c) if (sources&(1u<<c)) {
            for (int p=0;p<128;++p) {
                out.off(notes[c][p]);
                depth[c][p]=0;
            }
        }
        sources=0;
        out.lift(pedals);
        for (int c=0;bends && c<Addresses;++c) {
            if (bends&(1u<<c)) out.message(0xe0,c,0,64);
        }
        pedals=bends=0;
    }
    template<class T> void forward(Output& out,T& t,u8 src,u8 type,u8 a,u8 b) {
        const u8 dest=t.address();
        if (type==0x90) {
            if (t.mode==Mono) release(out);
            sources|=1u<<src;
            if (!depth[src][a]) out.on(notes[src][a],dest,int(a)+t.transpose,t.velocity?t.velocity:b);
            if (depth[src][a]<255) ++depth[src][a];
        } else if (type==0x80) {
            if (depth[src][a] && !--depth[src][a]) out.off(notes[src][a],b);
        } else {
            if (type==0xb0) {
                if (a==120 || a==123) { release(out); return; }
                if (a==64) { out.pedal(pedals,dest,b); return; }
            }
            if (type==0xe0) {
                if (a==0 && b==64) bends&=~(1u<<dest);
                else bends|=1u<<dest;
            }
            if (type==0xa0) {
                int p=int(a)+t.transpose;
                if (p<0 || p>127) return;
                a=u8(p);
            }
            out.message(type,dest,a,b);
        }
    }
};
struct RoutingState {
    InputVoices thru[Tracks];
    u32 received, last, lastAt, suppressed;
    u8 tab, learn, map, lastSource;
};
} // namespace msf
