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
    void header(const char* title) {
        box(0,0,480,224,Bg);
        label(9,8,title,White);
        label(169,5,s->song.engines&PatternOnly?"SEQ ON":"SEQ OFF",s->song.engines&PatternOnly?Mint:Dim,1);
        label(169,16,s->song.engines&TakeOnly?"TAKES ON":"TAKES OFF",s->song.engines&TakeOnly?Mint:Dim,1);
        label(267,8,s->running ? "PLAY" : "STOP",s->running ? Mint : Dim);
        label(327,8,s->recording ? "REC" : s->armed(s->active) ? "ARM" : "---",
              s->recording || s->armed(s->active) ? Red : Line);
        b.start().num(s->song.bpm,3);
        right(441,8,b.data,White);
        label(447,14,"BPM",Dim,1);
        for (int i=0; i<Tracks; ++i) {
            const Track& t = s->song.tracks[i];
            int x = 8+i*117;
            unsigned fg = i == s->active ? Bg : color(i);
            box(x,30,113,28,i == s->active ? color(i) : Panel);
            b.start("T").num(i+1).add(t.bus?" B":s->out.link==Host1?" A":" C").num(t.channel+1,2);
            label(x+6,37,b.data,fg);
            label(x+83,46,sourceName(t.source),fg,1);
            if (s->armed(i)) box(x+98,34,10,6,i == s->active ? Bg : Red);
            if (t.mute || t.solo || !t.enabled)
                label(x+83,34,t.mute ? "M" : t.solo ? "S" : "-",fg,1);
        }
    }
    void knob(int i,const char* name,int value,const char* text=0) {
        int x=8+i*117;
        box(x,173,113,46,Panel);
        box(x,173,113,3,color(i));
        label(x+6,181,name,color(i),1);
        if (!text) text = b.start().num(value).data;
        label(x+6,197,text,White);
    }
    void live() {
        Track& t = s->track();
        static const char* const modes[] = {"POLY","MONO","DRUM"};
        label(9,70,modes[t.mode],color(s->active));
        b.start("OCT ").num(t.octave).add("  TR ").num(t.transpose);
        label(79,70,b.data,White);
        const Port& port=s->out.bus(t.address());
        label(297,70,port.online?(port.field?"OS":t.bus?"H2":port.link==Host1?"H1":"USB"):"OFF",port.online?Mint:Red);
        if (s->localPedals[s->active] || s->manualPedals[s->active]) label(344,73,"SUS",Gold,1);
        b.start("V ").num(t.velocity);
        right(470,70,t.velocity ? b.data : "TOUCH",Gray);
        // F to E, two octaves. Sharps overlay the white key boundaries.
        static const int naturals[] = {0,2,4,6,7,9,11};
        for (int oct=0; oct<2; ++oct) {
            for (int i=0; i<7; ++i) {
                int n=oct*12+naturals[i], x=9+(oct*7+i)*33;
                box(x,96,31,56,s->keyDown[n] ? color(s->active) : White);
                if (i==4) box(x+13,142,5,4,Line);
            }
            for (int i=0; i<6; ++i) if (i!=3) {
                int n=oct*12+naturals[i]+1, x=9+(oct*7+i+1)*33-11;
                box(x,96,21,36,Bg);
                box(x+2,96,17,33,s->keyDown[n] ? color(s->active) : Raised);
            }
        }
        for (int i=0; i<4; ++i) {
            Text tag;
            tag.start("CC ").num(t.cc[i]);
            knob(i,tag.data,t.value[i]);
        }
        label(9,159,"MIC SUSTAIN   /   SHIFT: CH  VEL  TRANSPOSE  TEMPO   /   HELP",Dim,1);
    }
    void recorder() {
        Project& p=s->song;
        const char* const mode[]={"REPLACE","OVERDUB","LOOP","STEP"};
        for (int i=0;i<Tracks;++i) {
            Track& t=p.tracks[i];
            int y=66+i*26;
            b.start("T").num(i+1).ch(' ').add(s->recordMask & (1u<<i) ? "REC" : s->armed(i) ? "ARM" : "   ");
            label(9,y,b.data,color(i));
            box(100,y,200,14,Panel);
            box(100,y,(t.take.count*200)>>12,14,color(i));
            b.start().num(t.take.count).add(" EV");
            right(469,y,b.data,White);
        }
        knob(0,"MODE",0,mode[p.recMode]);
        knob(1,"LOOP BARS",p.bars);
        knob(2,"QUANTIZE",0,p.quant ? division(p.quant-1) : "FREE");
        inputKnob(3);
    }
#include "sequence_view.inc"
#include "routing_view.inc"
#include "roll_view.inc"
#include "projects_view.inc"
#include "midi_files_view.inc"
#include "harmony_view.inc"
    void help() {
        label(10,69,"MIDI STUDIO FIELD",Mint); right(470,69,Version,Dim,1);
        label(10,92,"T1-4 TRACK    SHIFT + T  MUTE");
        label(10,112,"BLUE + T SOLO   GRAY + T ARM");
        label(10,132,"OCHRE + T SEQ    RED + T REC");
        label(10,152,"BLUE + RED TURN  BEND");
        label(10,172,"SEQ / TAPE   SHIFT + STOP PANIC");
        label(10,199,"EXIT  SHIFT + HOLD BLUE + CLICK RED",Gold);
    }
    void draw(void* canvas, Studio& studio) {
        frame = canvas;
        s = &studio;
        header(s->help ? "HELP" : s->page==Sequencer ? "SEQUENCER" : s->page==Recorder ? "RECORDER" : s->page==Settings ? "SETTINGS" : s->page==Routing ? "MIDI ROUTING" : s->page==Editor ? "PIANO ROLL" : s->page==Projects ? (s->midiFiles.visible?"MIDI FILES":"PROJECTS") : s->page==Arp ? "ARPEGGIATOR" : s->page==Chord ? "CHORD MODE" : "LIVE PLAY");
        if (s->help) help();
        else if (s->page==Routing) routing();
        else if (s->page==Editor) pianoRoll();
        else if (s->page==Projects && s->midiFiles.visible) midiBrowser();
        else if (s->page==Projects) projects();
        else if (s->page==Arp) arpeggiator();
        else if (s->page==Chord) chordMode();
        else if (s->page==Sequencer) sequence();
        else if (s->page==Settings) settings();
        else if (s->page==Recorder) recorder();
        else live();
        if (s->message.n && !due(s->now,s->toastEnd)) {
            box(8,94,464,38,Bg);
            label(15,106,s->message.data,Gold);
        }
    }
};
} // namespace msf
