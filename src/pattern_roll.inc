// SPDX-License-Identifier: MIT
// The sequencer adapter addresses the real bank by step and voice. No Take
// conversion. Multi-note edits use the existing history scratch for atomicity.
    bool musicalRoll() const { return mode==Recorder || mode==Sequencer; }
    enum { Stride=Voices+1, CutNotes=Quantize+1, PasteNotes, SplitNotes };
    static_assert(Stride*Steps<=Events,"pattern selection indices fit the roll");
    u32 cell() { return unit(pattern().rate)*PerTick; }
    int column() { return limit(quotient(roll.time+cell()/2,cell()),0,pattern().length); }
    void openRoll() {
        roll.automation=roll.ranging=false;
        roll.deselect(); roll.snap=true; roll.length=0;
        roll.time=takeTime[active]; roll.zoom=takeZoom[active];
        if (mode==Recorder) { roll.grid=takeGrid[active]; roll.open(track().take); return; }
        roll.time=edit.cursor*cell(); roll.grid=pattern().rate;
        roll.zoom=2;
        locatePattern(true);
    }
    void locatePattern(bool nearest=false) {
        PianoRoll& r=roll;
        int i=column();
        r.focus=Events;
        if (i>=pattern().length) return;
        const Step& st=pattern().steps[i];
        if (r.automation) {
            if (st.ccOn) {
                r.focus=i*Stride+Voices;
                if (nearest) { r.cc=st.cc; r.value=st.value; }
            }
        } else if (st.count) {
            int n=st.find(r.pitch);
            if (n<0 && nearest) n=limit(edit.tone,0,st.count-1);
            if (n>=0) {
                r.focus=i*Stride+n;
                if (nearest) { r.pitch=st.tones[n].pitch; r.velocity=st.tones[n].velocity; }
            }
        }
    }
    void movePatternCursor(int d) {
        const int distance=roll.snap?int(roll.width()):int(PerTick);
        roll.time=limit(int(roll.time)+d*distance,0,int(pattern().length*cell()));
        locatePattern();
    }
    void browsePattern(int d) {
        PianoRoll& r=roll;
        int at=r.focus==Events?column()*Stride-(d>0?1:0):int(r.focus);
        for (at+=d;at>=0 && at<pattern().length*Stride;at+=d) {
            const Step& st=pattern().steps[at/Stride];
            int j=at%Stride;
            if (r.automation?(j!=Voices || !st.ccOn):j>=st.count) continue;
            r.focus=at; r.time=(at/Stride)*cell();
            if (r.automation) { r.cc=st.cc; r.value=st.value; }
            else { r.pitch=st.tones[j].pitch; r.velocity=st.tones[j].velocity; }
            return;
        }
    }
    void releasePattern() {
        releasePlayback(active,PatternOnly);
        out.cancel(PatternOnly,active);
    }
    void insertTone(int pitch,int velocity) {
        PianoRoll& r=roll;
        int i=column();
        if (i>=pattern().length || (!r.automation && (pitch<0 || pitch>127))) {
            toast("OUTSIDE PATTERN"); return;
        }
        Step& st=pattern().steps[i];
        if (r.automation) {
            snapshot(); st.cc=r.cc; st.value=r.value; st.ccOn=1;
        } else {
            int n=st.find(pitch);
            if (n<0 && st.count==Voices) { toast("STEP FULL"); return; }
            snapshot();
            int len=r.length?limit(quotient(r.length,PerTick),1,65535):n<0?0:st.tones[n].length;
            st.put(pitch,velocity,len);
            r.pitch=pitch; r.velocity=velocity;
        }
        r.deselect(); locatePattern(); releasePattern();
    }
    void patternLoop(int key) {
        Pattern& p=pattern();
        int i=column(),end=p.out?p.out:p.length;
        if ((key==0 && i>=end) || (key==1 && i<=p.in)) { toast("CHECK LOOP BOUNDS"); return; }
        if (running) stop();
        snapshot();
        if (key==0) p.in=i;
        if (key==1) p.out=i;
        if (key==2) p.loop^=1;
    }
    bool copyPatternNotes() {
        PianoRoll& r=roll;
        if (!r.selected && r.focus==Events) return false;
        Pattern& clip=edit.clip;
        clip.init(); clip.length=0;
        int first=-1;
        for (int i=0;i<pattern().length;++i) {
            const Step& st=pattern().steps[i];
            for (int n=r.automation?int(Voices):0;n<(r.automation?(st.ccOn?Stride:0):int(st.count));++n) {
                if (!r.chosen(i*Stride+n)) continue;
                if (first<0) first=i;
                int at=i-first;
                Step& dest=clip.steps[at];
                if (!dest.count) {
                    dest=st; dest.count=0; dest.ccOn=r.automation;
                }
                if (!r.automation) {
                    const Tone& a=st.tones[n];
                    dest.put(a.pitch,a.velocity,a.length);
                }
                clip.length=at+1;
            }
        }
        edit.clipValid=first>=0; edit.clipCC=r.automation;
        return edit.clipValid;
    }
    static void inheritTiming(Step& dest,const Step& from) {
        if (dest.count || dest.ccOn || dest.tie || dest.gate || dest.chance!=100 ||
            dest.repeat!=1 || dest.micro) return;
        dest.gate=from.gate; dest.chance=from.chance; dest.repeat=from.repeat;
        dest.tie=from.tie; dest.micro=from.micro;
    }
    // Move or transpose the complete selection as one transaction, including
    // adjacent voices. Reject collisions without erasing any destination.
    bool stagePattern(int action,int d,u32* marks) {
        Pattern& src=pattern();
        Pattern& work=edit.scratch;
        PianoRoll& r=roll;
        const bool paste=action==PasteNotes,split=action==SplitNotes;
        if (!paste && !split && !r.selected && r.focus==Events) return false;
        if (paste && (!edit.clipValid || edit.clipCC!=r.automation)) return false;
        work=src;
        bool any=false;
        const int width=unit(src.rate);
        // Preserve the voice order as well as all automation for in-place
        // changes. This also keeps the leading voice stable on a mono track.
        if (action==Transpose || action==ChangeValue || action==ChangeLength ||
            (action==MoveTime && !r.snap)) {
            for (int i=0;i<src.length;++i) {
                Step& st=work.steps[i];
                if (r.automation && st.ccOn && r.chosen(i*Stride+Voices)) {
                    if (action==ChangeValue) st.value=limit(st.value+d,0,127);
                    if (action==ChangeLength) st.cc=limit(st.cc+d,0,119);
                    if (action==MoveTime) st.micro=limit(st.micro+d,-24,24);
                    any=action!=Transpose;
                }
                if (r.automation) continue;
                for (int j=0;j<st.count;++j) if (r.chosen(i*Stride+j)) {
                    Tone& tone=st.tones[j];
                    if (action==Transpose) {
                        if (tone.pitch+d<0 || tone.pitch+d>127) return false;
                        tone.pitch+=d;
                    }
                    if (action==MoveTime) st.micro=limit(src.steps[i].micro+d,-24,24);
                    if (action==ChangeValue) tone.velocity=limit(tone.velocity+d,1,127);
                    if (action==ChangeLength) tone.length=limit(int(src.ticks(i,j,track().gate))+
                        d*int(r.snap?unit(r.grid):1u),1,65535);
                    marks[i]|=1u<<j;
                    any=true;
                }
                if (action==Transpose) for (int j=0;j<st.count;++j)
                    if (st.find(st.tones[j].pitch)!=j) return false;
            }
            if (r.automation) for (int i=0;i<src.length;++i)
                if (src.steps[i].ccOn && r.chosen(i*Stride+Voices)) marks[i]|=1u<<Voices;
            return any;
        }
        if (split) {
            int at=column();
            if (at<=0 || at>=src.length || r.automation) return false;
            Step& dest=work.steps[at];
            for (int i=0;i<at;++i) for (int j=0;j<src.steps[i].count;++j) {
                if (r.selected && !r.marked[i*Stride+j]) continue;
                int len=src.ticks(i,j,track().gate),left=(at-i)*width;
                if (len<=left) continue;
                Tone& n=work.steps[i].tones[j];
                if (dest.find(n.pitch)>=0 || dest.put(n.pitch,n.velocity,len-left)<0) return false;
                n.length=left; any=true;
            }
            return any;
        }
        const Pattern& from=paste?edit.clip:src;
        if (!paste) for (int i=0;i<src.length;++i) {
            Step& dst=work.steps[i];
            if (r.automation) {
                if (r.chosen(i*Stride+Voices)) dst.ccOn=0;
            } else for (int j=dst.count-1;j>=0;--j) if (r.chosen(i*Stride+j)) dst.erase(j);
        }
        if (action==CutNotes) return true;
        for (int i=0;i<from.length;++i) {
            const Step& st=from.steps[i];
            for (int j=r.automation?int(Voices):0;j<(r.automation?(st.ccOn?Stride:0):int(st.count));++j) {
                if (!paste && !r.chosen(i*Stride+j)) continue;
                int at=paste?column()+i:i;
                if (action==MoveTime && r.snap) {
                    int shift=(d*int(r.width())/PerTick)/width;
                    at+=shift?shift:(d<0?-1:1);
                }
                if (action==Quantize) at=quotient(snapped(i*cell(),r.grid+1)+cell()/2,cell());
                if (at<0 || at>=src.length) return false;
                Step& dst=work.steps[at];
                if (paste || at!=i) inheritTiming(dst,st);
                if (action==Quantize) dst.micro=0;
                if (r.automation) {
                    if (dst.ccOn) return false;
                    dst.ccOn=1;
                    dst.cc=st.cc; dst.value=st.value;
                    marks[at]|=1u<<Voices;
                } else {
                    Tone n=st.tones[j];
                    int pitch=n.pitch;
                    if (dst.find(pitch)>=0 || dst.count==Voices) return false;
                    marks[at]|=1u<<dst.put(pitch,n.velocity,n.length);
                }
                any=true;
            }
        }
        return any;
    }
    void patternChange(int action,int d=0) {
        u32 marks[Steps]={};
        if (!stagePattern(action,d,marks)) { toast("CHECK NOTES / RANGE"); return; }
        snapshot(); pattern()=edit.scratch;
        releasePattern();
        PianoRoll& r=roll;
        r.deselect(); r.focus=Events;
        for (int i=0;i<Steps;++i) if (marks[i]) for (int j=0;j<Stride;++j) if (marks[i]&(1u<<j)) {
            int id=i*Stride+j;
            r.marked[id]=1; ++r.selected;
            if (r.focus==Events) {
                r.focus=id; r.time=i*cell();
                const Step& st=pattern().steps[i];
                if (j==Voices) { r.cc=st.cc; r.value=st.value; }
                else { r.pitch=st.tones[j].pitch; r.velocity=st.tones[j].velocity; }
            }
        }
        if (!r.selected) locatePattern();
    }
    void patternAction(int k,bool shift) {
        PianoRoll& r=roll;
        if (k==Click) {
            if (r.focus==Events) { toast("NO EVENT HERE"); return; }
            int id=r.focus;
            r.marked[id]^=1;
            if (r.marked[id]) { ++r.selected; locatePattern(true); } else --r.selected;
        }
        if (k==Left || k==Right) {
            int d=k==Left?-1:1;
            if (shift) browsePattern(d); else moveRoll(d);
        }
        if (k==Lift) {
            if (!copyPatternNotes()) { toast("SELECT NOTES"); return; }
            if (shift) toast("COPIED");
            else patternChange(CutNotes);
        }
        if (k==Drop) patternChange(PasteNotes);
        if (k==Cut) patternChange(SplitNotes);
    }
    void patternTool() {
        PianoRoll& r=roll;
        if (section==Undo || section==Redo) {
            restore(section==Redo); r.deselect();
            r.time=minU(r.time,pattern().length*cell());
            locatePattern(true);
        }
        if (section==SnapNotes) patternChange(Quantize);
        if (section==SwitchCC) {
            r.automation=!r.automation; r.ranging=false;
            r.deselect(); locatePattern(true);
        }
        if (section==Deselect) { r.deselect(); r.ranging=false; }
        if (section==SelectRange && !r.ranging) {
            r.deselect(); r.ranging=true; r.anchor=r.time;
            toast("MOVE TO RANGE END"); setup=false; return;
        }
        if (section==SelectChord && r.automation) { toast("CHORD / SWITCH TO NOTES"); return; }
        if (section<=SelectAll) {
            int first=0,last=pattern().length-1;
            if (section==SelectChord) first=last=column();
            if (section==SelectRange) {
                first=quotient(r.anchor+cell()/2,cell()); last=column();
                if (first>last) { int tmp=first; first=last; last=tmp; }
            }
            r.deselect(); r.ranging=false;
            for (int i=first;i<=last && i<pattern().length;++i) {
                const Step& st=pattern().steps[i];
                for (int j=r.automation?int(Voices):0;j<(r.automation?(st.ccOn?Stride:0):int(st.count));++j) {
                    r.marked[i*Stride+j]=1; ++r.selected;
                }
            }
        }
        setup=false;
    }
