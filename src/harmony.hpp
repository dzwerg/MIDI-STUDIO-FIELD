// SPDX-License-Identifier: MIT
#pragma once
#include "pattern.hpp"
namespace msf {
enum ArpOrder { Rising, Falling, Mirror, Shuffle, Played };
inline const char* arpName(int n) {
    static const char* const names[]={"UP","DOWN","UP/DOWN","RANDOM","PLAYED"};
    return names[n];
}
struct ArpConfig {
    u8 enabled,order,octaves,rate,gate,swing,hold;
    void init() {
        enabled=order=hold=swing=0;
        octaves=1; rate=4; gate=65;
    }
};
struct Shape {
    i8 offset[Voices];
    u8 count,reference,velocity;
    i8 inversion,octave,transpose;
    // Rotate the bass or top voice through octaves, retaining learned order.
    int pitches(int* result,int root) const {
        for (int j=0;j<count;++j) result[j]=root+offset[j]+octave*12+transpose;
        for (int i=0;i<(inversion<0?-inversion:inversion);++i) {
            int pick=0;
            for (int j=1;j<count;++j)
                if (inversion>0 ? result[j]<result[pick] : result[j]>result[pick]) pick=j;
            int edge=result[pick];
            for (int j=0;j<count;++j)
                if (inversion>0 ? result[j]>edge : result[j]<edge) edge=result[j];
            if (inversion>0) result[pick]+=12*(1+(edge-result[pick])/12);
            else result[pick]-=12*(1+(result[pick]-edge)/12);
        }
        return count;
    }
    bool contains(int x) const {
        for(int i=0;i<count;++i) if (offset[i]==x) return true;
        return false;
    }
    bool append(int x) {
        if (count==Voices || x<-48 || x>48 || contains(x)) return false;
        offset[count++]=x;
        return true;
    }
    void erase(int n) {
        if (!n || n>=count) return;
        for (int i=n+1;i<count;++i) offset[i-1]=offset[i];
        offset[--count]=0;
        inversion=limit(inversion,1-count,count-1);
    }
    void init() { clear(*this); count=1; reference=60; }
};
struct ChordConfig {
    Shape shapes[Banks];
    u8 enabled,selected;
    Shape& current() { return shapes[selected]; }
    const Shape& current() const { return shapes[selected]; }
    void init() {
        enabled=selected=0;
        const i8 presets[Banks][3]={{4,7,0},{3,7,0},{4,7,10},{4,7,11},
            {3,7,10},{5,7,0},{7,12,0},{0,0,0}};
        for (int i=0;i<Banks;++i) {
            Shape& shape=shapes[i];
            shape.init();
            for (int j=0;j<3 && presets[i][j];++j) shape.append(presets[i][j]);
        }
    }
    int expand(u8* notes,int root,bool generate) const {
        int n=0;
        int values[Voices]={root};
        const int size=generate?current().pitches(values,root):1;
        for (int j=0;j<size;++j)
            if (values[j]>=0 && values[j]<=127) notes[n++]=values[j];
        return n;
    }
};
struct ChordEdit {
    Shape draft,clip;
    u8 index;
    bool learning;
};
struct Root {
    Voice voices[Voices];
    u8 notes[Voices],count;
    bool arp;
};
struct InputRoot {
    Root root;
    u8 source,note,depth;
};
struct Performance {
    Root keys[Keys];
    InputRoot external[64];
    Voice pulse;
    u8 playOrder[128],owners[128],originalVelocity[128],pitches[128],velocity[128];
    u16 size,held,length;
    u8 note;
    bool sounding,started,dirty;
    u32 phase,next,end;
    void add(u8 n,u8 v) {
        if (!owners[n] && !originalVelocity[n]) playOrder[size++]=n;
        originalVelocity[n]=v;
        ++owners[n]; ++held; dirty=true;
    }
    void remove(u8 n,bool hold) {
        if (!owners[n]) return;
        --held;
        if (--owners[n] || hold) return;
        originalVelocity[n]=0;
        for (int i=0;i<size;++i) if (playOrder[i]==n) {
            for (int j=i+1;j<size;++j) playOrder[j-1]=playOrder[j];
            --size;
            if (!size) length=0;
            break;
        }
        dirty=true;
    }
    void empty() {
        size=held=length=0;
        clear(owners); clear(originalVelocity);
        started=dirty=false;
    }
    void build(const ArpConfig& a) {
        clear(velocity); length=0;
        for (int oct=0;oct<a.octaves;++oct) for (int j=0;j<size;++j) {
            int p=playOrder[j]+oct*12;
            if (p>127 || velocity[p]) continue;
            velocity[p]=originalVelocity[playOrder[j]];
            if (a.order==Played) pitches[length++]=p;
        }
        if (a.order!=Played)
            for (int p=0;p<128;++p) if (velocity[p]) pitches[length++]=p;
        dirty=false;
    }
    int nextPitch(const ArpConfig& a,u32& random) const {
        if (!length) return -1;
        if (length==1) return pitches[0];
        u32 index=modulo(phase,length);
        if (a.order==Falling) index=length-1-index;
        if (a.order==Mirror) {
            u32 cycle=2*(length-1);
            index=modulo(phase,cycle);
            if (index>=length) index=cycle-index;
        }
        if (a.order==Shuffle) {
            random^=random<<13; random^=random>>17; random^=random<<5;
            index=modulo(random,length);
        }
        return pitches[index];
    }
};
} // namespace msf
