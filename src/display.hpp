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
    unsigned held;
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
    bool controller() const {
        const Project& p=s->song;
        if (s->running || s->recording || p.engines || p.clockOut || p.slave ||
            p.transportIn || p.transportOut) return false;
        for (const Track& t:p.tracks) if (t.arp.enabled || t.chord.enabled) return false;
        return true;
    }
    void live() {
        Track& t = s->track();
        static const char* const modes[] = {"POLY","MONO","DRUM"};
        label(9,70,modes[t.mode],color(s->active));
        b.start("OCT ").num(t.octave).add("  TR ").num(t.transpose);
        label(79,70,b.data,White);
        label(279,70,t.route.local?"KEYS ON":"KEYS OFF",t.route.local?Mint:Red);
        if (s->localPedals[s->active] || s->manualPedals[s->active]) label(252,73,"SUS",Gold,1);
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
        if (shift) {
            liveSetupKnobs();
            label(9,159,"SHIFT   /   RELEASE FOR DIRECT CC CONTROL",Gold,1);
            return;
        }
        for (int i=0; i<4; ++i) {
            Text tag;
            tag.start("CC ").num(t.cc[i]);
            if (held&(1u<<i)) knob(i,"ASSIGN CC",t.cc[i]);
            else if ((held&1) && i==3) knob(i,"PITCH BEND",s->bend);
            else knob(i,tag.data,t.value[i]);
        }
        if (controller()) label(9,159,"CONTROLLER",Mint,1);
        label(81,159,"MIC SUSTAIN   ARROWS OCTAVE   SHIFT + BLUE CHANNEL   OCHRE MODE",Dim,1);
    }
#include "setup_view.inc"
    void recorder() {
        Project& p=s->song;
        label(9,68,s->recording?"RECORDING":s->running?"PLAYING":"READY",s->recording?Red:Mint);
        label(160,68,recordMode(),Gold);
        right(470,71,p.manualArm?"MANUAL ARM":"ARM FOLLOWS TRACK",Dim,1);
        for (int i=0;i<Tracks;++i) {
            Track& t=p.tracks[i];
            int y=88+i*17;
            if (i==s->active) box(8,y-2,464,16,Panel);
            b.start("T").num(i+1);
            label(12,y,b.data,color(i));
            label(53,y+3,s->recordMask & (1u<<i) ? "REC" : s->armed(i) ? "ARM" : "---",s->armed(i)?Red:Dim,1);
            box(100,y+3,210,7,Raised);
            if (t.take.count) box(100,y+3,1+((t.take.count*209)>>12),7,color(i));
            b.start().num(t.take.count).add(" EVENTS");
            right(467,y+3,t.take.count?b.data:"EMPTY",t.take.count?White:Dim,1);
        }
        label(9,158,s->recording?"REC FINISH TAKE   /   STOP FINISH AND STOP":
              "REC   PLAY THE KEYS   STOP   PLAY      /      SYNTH RECORD SETUP",Mint,1);
        knob(0,"TRACK / SETUP",s->active+1);
        knob(1,"OUTPUT CH / AUTO",s->track().channel+1);
        knob(2,"ARM",0,s->armed(s->active)?"ON":"OFF");
        knob(3,"TRACK TAKE",0,s->track().source&TakeOnly?"ON":"OFF");
    }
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
        else if (s->setup) setupView();
        else if (s->page==TrackList) tracks();
        else if (s->page==Concert) concert();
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
        if (s->replacing()) {
            b.start("REPLACE TAKE");
            for (int i=0;i<Tracks;++i) if (s->replaceMask&(1u<<i)) b.add(" T").num(i+1);
            dialog(b.data,"REC AGAIN TO REPLACE");
        }
    }
};
} // namespace msf
