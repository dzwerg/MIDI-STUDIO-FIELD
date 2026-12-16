// SPDX-License-Identifier: MIT
#pragma once
#include "studio.hpp"
namespace msf {
enum Ink {
    Bg=OP1F_COLOUR(12,17,20), Panel=OP1F_COLOUR(31,39,44), Raised=OP1F_COLOUR(48,57,62),
    Line=OP1F_COLOUR(69,81,87), Dim=OP1F_COLOUR(169,182,182), White=OP1F_COLOUR(239,242,230),
    Blue=OP1F_COLOUR(111,185,244), Gold=OP1F_COLOUR(234,177,89), Gray=OP1F_COLOUR(193,201,206),
    Red=OP1F_COLOUR(255,104,75), Mint=OP1F_COLOUR(108,229,178)
};
inline Ink color(int i) {
    static const Ink inks[] = {Blue,Gold,Gray,Red};
    return inks[i&3];
}
struct Display {
    void* frame;
    Studio* s;
    bool shift;
    Text b;
    void box(int x,int y,int w,int h,unsigned ink) {
        if (w>0 && h>0) op1f_paint_box(frame,x,y,w,h,ink);
    }
    void label(int x,int y,const char* text,unsigned ink=White,int scale=2) {
        op1f_paint_text(frame,x,y,text,ink,scale);
    }
    void right(int end,int y,const char* text,unsigned ink=White,int scale=2) {
        int n=0;
        while (text[n]) ++n;
        label(end - n*6*scale,y,text,ink,scale);
    }
#include "status_view.inc"
    void knob(int i,const char* name,int value,const char* text=0) {
        int x=8+i*117;
        box(x,173,113,46,Panel);
        box(x,173,113,3,color(i));
        label(x+6,181,name,color(i),1);
        if (!text) text = b.start().num(value).data;
        unsigned n=0;
        while (text[n]) ++n;
        label(x+6,n>8?199:197,text,White,n>8?1:2);
    }
    const char* noteName(unsigned pitch) {
        static const char* const names[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
        return b.start(names[pitch%12]).num(int(pitch/12)-1).data;
    }
    // A filled fader shares its colour with the physical encoder.
    void fader(int i,int value,int top=53,int height=105) {
        const int x=8+i*117;
        box(x,top,113,height,Panel);
        for (int j=0;j<17;++j) {
            int y=top+height-10-(j*(height-20))/16;
            int w=j%4?44:62;
            box(x+56-w/2,y,w,2,j*127<=value*16?color(i):Line);
        }
        int y=top+height-10-(value*(height-20))/127;
        box(x+14,y-2,85,6,color(i));
        box(x+16,y,81,1,Bg);
    }
    void live() {
        Track& t=s->track();
        for (int i=0;i<4;++i) {
            bool pitch=shift && i==3;
            fader(i,pitch?(s->bend+8192)/129:t.value[i],44,118);
            Text tag;
            tag.start("CC ").num(t.cc[i]);
            knob(i,pitch?"PITCH BEND":tag.data,pitch?s->bend:t.value[i]);
        }
    }
#include "setup_view.inc"
#include "sequence_view.inc"
#include "routing_view.inc"
#include "roll_view.inc"
#include "projects_view.inc"
#include "midi_files_view.inc"
#include "harmony_view.inc"
#include "help_view.inc"
    void draw(void* canvas, Studio& studio) {
        frame = canvas;
        s = &studio;
        header();
        if (s->help) help();
        else if (s->setup) tools();
        else if (s->page==TrackList) tracks();
        else if (s->page==Concert) concert();
        else if (s->page==Routing) routing();
        else if (s->page==Editor) {
            if (s->mode==Live || s->mode==Concert) keyboardEdit();
            if (s->mode==Recorder) pianoRoll();
            if (s->mode==Sequencer) sequence();
            if (s->mode==Arp) arpEdit();
            if (s->mode==Chord) chordMode();
        }
        else if (s->page==Projects && s->midiFiles.visible) midiBrowser();
        else if (s->page==Projects) projects();
        else if (s->page==Arp) arpeggiator();
        else if (s->page==Chord) chordMode();
        else if (s->page==Sequencer) sequence();
        else if (s->page==Settings) settings();
        else if (s->page==Recorder) pianoRoll();
        else live();
        notice();
        if (!s->help && s->confirmClear)
            dialog("REPLACE CONTENT?",s->message.data);
        if (s->replacing()) {
            b.start("REPLACE TAKE");
            for (int i=0;i<Tracks;++i) if (s->replaceMask&(1u<<i)) b.add(" T").num(i+1);
            dialog(b.data,"REC AGAIN TO REPLACE");
        }
    }
};
} // namespace msf
