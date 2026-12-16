// SPDX-License-Identifier: MIT
// Test doubles implement only the Field callbacks this adapter calls.
// The target build always includes the real header and the real card.
#pragma once
#include <cassert>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <cstdio>
#define OP1F_NAMED(x)
#define OP1F_COLOUR(r,g,b) ((((r)&248)<<8)|(((g)&252)<<3)|((b)>>3))
enum { OP1F_DOWN=1, OP1F_DOWN_SHIFT, OP1F_UP, OP1F_TURN, OP1F_SEEN=2 };
struct Op1fCard { unsigned id; };
struct Op1fInput {
    unsigned bytes, what, key;
    int turn;
    unsigned mode, screen, shift, mine;
    const unsigned* record;
    unsigned thread;
};
struct Op1fFrame {
    unsigned bytes, frame, ms, mode, screen, shift, popup;
    const Op1fCard* page;
    unsigned disk;
    void* canvas;
};
struct Op1fBlock {
    unsigned bytes, point, host, frames;
    int* left;
    int* right;
    unsigned period, playing, block;
};
extern "C" const Op1fCard op1f_card_midi_studio = {7};
namespace test {
static Op1fFrame frame;
static bool rx=true, field=false, dispatcher=false;
static unsigned passed,passedStatus;
alignas(32) static unsigned char memory[2097152];
static bool memoryReady=true;
static std::map<std::string,std::vector<unsigned char>> files;
static int writeMode=0,readMode=0,removeMode=0;
static unsigned reads,writes,removes;
static std::vector<unsigned> native;
static std::vector<unsigned> stock;
static void passUsb(unsigned,const void* p,int n) {
    const unsigned* data=static_cast<const unsigned*>(p);
    if (n>0 && data) stock.insert(stock.end(),data,data+n/4);
}
static bool usb, busy, acceptOpen=true, stage=true;
static unsigned host, stalled, put[3], queued[3];
static std::vector<unsigned> portA,portB;
static unsigned show, close, locked, drawing;
static std::vector<unsigned> sent;
static std::vector<std::string> labels;
// Use the paint API's 6x7 cell metrics. Check visible text only, allowing
// an opaque modal background to replace complete labels below it.
struct LabelBox { int x,y,w,h; std::string text; };
static bool checkLayout;
static std::vector<LabelBox> visibleText;
static void cover(int x,int y,int w,int h) {
    for (auto it=visibleText.begin();it!=visibleText.end();) {
        if (x<=it->x && y<=it->y && x+w>=it->x+it->w && y+h>=it->y+it->h)
            it=visibleText.erase(it);
        else ++it;
    }
}
static void addLabel(int x,int y,int w,int h,const char* text) {
    if (!w) return;
    for (const auto& a:visibleText) {
        if (x>=a.x+a.w || y>=a.y+a.h || x+w<=a.x || y+h<=a.y) continue;
        std::fprintf(stderr,"Overlap %s at %d/%d and %s at %d/%d\n",a.text.c_str(),a.x,a.y,text,x,y);
        assert(false);
    }
    if (y>=173 && y!=181 && y!=197 && y!=199) {
        // Help uses full-width lines instead of the four turn controls.
        assert(y==196 || y==208);
    }
    visibleText.push_back(LabelBox{x,y,w,h,text});
}
static bool textIs(const char* line) {
    for (const auto& t:labels) if (t==line) return true;
    return false;
}
}
namespace msf {
bool fieldReady() { return test::field; }
bool fieldWrite(u8 status,u8 pitch,u8 velocity) {
    assert(!test::locked && pitch<128 && velocity<128);
    assert((status&0xf0)==0x80 || ((status&0xf0)==0x90 && velocity>0));
    if (!test::field) return false;
    test::native.push_back((status<<16)|(pitch<<8)|velocity);
    return true;
}
static unsigned word(unsigned at) {
    if (at==0x8401bd68u) return test::host?2:test::usb?1:0;
    if (at==0x84009cd8u) return test::usb;
    unsigned ring=at<0x849b1498u?0:at<0x849b94b4u?1:2;
    unsigned offset=at-(0x849a947cu+ring*0x801cu);
    if (offset==4) return test::put[ring]-test::queued[ring];
    if (offset==12) return ring?0x8c09b1dc:0x8c091e40;
    if (offset==0x8014) return test::put[ring];
    if (offset==0x8018) return ring?(test::host>>(ring-1))&1:test::usb;
    assert(false);
    return 0;
}
static void submitUsb(unsigned index,const u32* data,unsigned n) {
    assert(!test::locked && n>0 && n<=128 && index<2);
    unsigned id=test::host ? 1+index : 0;
    if (test::busy || (test::stalled&(1u<<id))) return;
    if (id) assert(test::host & (1u<<index));
    else assert(test::usb && !index);
    auto& sink=id==2?test::portB:id?test::portA:test::sent;
    sink.insert(sink.end(),data,data+n);
    test::put[id]+=n;
}
}
enum { OP1F_NO_FILE=-1, OP1F_TOO_LARGE=-2, OP1F_NOT_NOW=-3, OP1F_FAILED=-6 };
static void* op1f_memory(const Op1fCard* c,unsigned ask) {
    assert(c==&op1f_card_midi_studio && ask==1);
    return test::memoryReady ? static_cast<void*>(test::memory) : nullptr;
}
static void checkFile(const Op1fCard* c,unsigned folder,const char* name) {
    assert(c==&op1f_card_midi_studio && folder==0 && !test::locked && test::drawing && !test::frame.disk);
    assert(test::frame.page==c && name && *name && std::strlen(name)<40);
    assert(!std::strchr(name,'/') && !std::strchr(name,'\\'));
}
static int op1f_list(const Op1fCard* c,unsigned f,char* names,unsigned room) {
    checkFile(c,f,"list");
    if (test::readMode) return test::readMode;
    unsigned n=0;
    for (const auto& file:test::files) {
        const auto& name=file.first;
        if (name.empty() || name.size()>=40 || name[0]=='.' || room<=name.size()) continue;
        std::memcpy(names,name.c_str(),name.size()+1);
        names+=name.size()+1; room-=name.size()+1;
        ++n;
    }
    return int(n);
}
static int op1f_read(const Op1fCard* c,unsigned f,const char* name,void* out,unsigned limit) {
    checkFile(c,f,name); ++test::reads;
    if (test::readMode) return test::readMode;
    auto it=test::files.find(name);
    if (it==test::files.end()) return OP1F_NO_FILE;
    if (it->second.size()>limit) return OP1F_TOO_LARGE;
    if (it->second.size()) std::memcpy(out,it->second.data(),it->second.size());
    return int(it->second.size());
}
static int op1f_write(const Op1fCard* c,unsigned f,const char* name,const void* bytes,unsigned n) {
    checkFile(c,f,name); ++test::writes;
    assert(n<=1048576);
    if (test::writeMode==1) return OP1F_FAILED;
    const unsigned char* b=static_cast<const unsigned char*>(bytes);
    test::files[name].assign(b,b+(test::writeMode==2 ? n/2:n));
    if (test::writeMode==3 && n) test::files[name].back()^=1;
    return int(n);
}
static int op1f_remove(const Op1fCard* c,unsigned f,const char* name) {
    checkFile(c,f,name); ++test::removes;
    if (test::removeMode) return OP1F_FAILED;
    return test::files.erase(name)?0:OP1F_NO_FILE;
}
static int op1f_stage(const Op1fCard*,unsigned ask) { return !ask && test::stage; }
static unsigned op1f_mask() { return test::locked++; }
static void op1f_unmask(unsigned n) { assert(test::locked == n+1); test::locked = n; }
static int op1f_page_show(const Op1fCard* c,void* doc,unsigned flags) {
    assert(!test::locked && c==&op1f_card_midi_studio && !doc && flags==0);
    ++test::show;
    return test::acceptOpen;
}
static void op1f_page_close(const Op1fCard* c) {
    assert(!test::locked && c==&op1f_card_midi_studio);
    ++test::close;
}
static void op1f_paint_box(void* canvas,int x,int y,int w,int h,unsigned) {
    assert(!test::locked && test::drawing && canvas);
    assert(x>=0 && y>=0 && w>0 && h>0 && x+w<=480 && y+h<=224);
    if (test::checkLayout) test::cover(x,y,w,h);
}
static int op1f_paint_text(void* canvas,int x,int y,const char* t,unsigned,int scale) {
    assert(canvas && !test::locked && test::drawing);
    int w = int(std::strlen(t))*6*scale;
    if (x<0 || y<0 || x+w>480 || y+7*scale>224) {
        std::fprintf(stderr,"Clipped text at %d/%d: %s\n",x,y,t);
        assert(false);
    }
    if (test::checkLayout) test::addLabel(x,y,w,7*scale,t);
    test::labels.emplace_back(t);
    return w;
}
