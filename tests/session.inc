// SPDX-License-Identifier: MIT
// Reproducible mixed gestures on fresh projects. Track emitted USB note
// lifetimes independently of Studio's owners, including blocked output.
static void sessionTests() {
    const unsigned choices[]={45,46,47,16,17,18,19,20,Tempo,Mixer,Drum,Help,Synth,
        T1,T2,T3,T4,Seq,Tape,Play,Stop,Rec,Left,Right,Lift,Drop,Cut,
        Click,Click+1,Click+2,Click+3};
    const int keys[]={39,40,41,42,28,32,29,22,30,31,23,48,24,49,25,50,51,26,52,27,53,13,14,15,Mic};
    test::checkLayout=true;
    unsigned hits=0,stops=0;
    for (unsigned run=1;run<=16;++run) {
        u32 seed=run*27449;
        auto next=[&]() {
            seed^=seed<<13;
            seed^=seed>>17;
            seed^=seed<<5;
            return seed;
        };
        test::files.clear();
        start();
        bool down[25]={};
        bool voices[16][128]={};
        bool sustain[16]={};
        auto drain=[&](unsigned frame) {
            for (const auto word:test::sent) {
                unsigned type=(word>>12)&15,ch=(word>>8)&15,p=(word>>16)&127;
                if (type==9 || type==8) {
                    if (voices[ch][p]!=(type==8)) {
                        std::fprintf(stderr,"unpaired event run %u frame %u type %u ch %u note %u\n",run,frame,type,ch,p);
                        assert(false);
                    }
                    voices[ch][p]=type==9;
                    if(type==9) ++hits;
                }
                if (type==11 && p==64) sustain[ch]=(word>>24)>=64;
            }
            test::sent.clear();
        };
        for(unsigned frame=0;frame<3000;++frame) {
            // Simulate backpressure independent of the musical timebase.
            if (frame%29==0) test::busy=(next()%3==0);
            for (int j=0;j<2;++j) {
                const unsigned choice=next()%100;
                if (choice<28) {
                    int i=next()%25;
                    key(keys[i],down[i]?OP1F_UP:OP1F_DOWN,1+next()%127);
                    down[i]=!down[i];
                } else if (choice<48) {
                    int c=next()%4, d=int(next()%11)-5;
                    if(d)turn(c,d,next()%6==0);
                } else {
                    unsigned k=choices[next()%(sizeof choices/sizeof *choices)];
                    if (next()%5==0) {key(Shift);tap(k);key(Shift,OP1F_UP);}
                    else tap(k);
                }
            }
            step(1+(next()%25)); drain(frame);
            if (frame%150==149) {
                test::busy=false;
                tap(Stop);step(0);drain(frame);
                assert(!device.lost && !studio.out.dropped && !studio.out.second.dropped);
                assert(!studio.out.queued() && !studio.recording && !studio.running && !studio.out.failed());
                ++stops;
                for(int c=0;c<16;++c) {
                    assert(!studio.out.pedalOwners[c]);
                    assert(!sustain[c]);
                    for (int n=0;n<128;++n)assert(!voices[c][n] && !studio.out.refs[c][n]);
                }
                // A regular STOP is also a valid save boundary. Validate
                // the new project without touching the actual filesystem.
                DiskWorkspace& w=*workspace();
                unsigned n=w.encode(studio.song,studio.song.name,0,1);
                if (!n || w.decode(n,0)!=Valid) {
                    std::fprintf(stderr,"save run %u frame %u\n",run,frame);
                    assert(false);
                }
            }
        }
    }
    test::files.clear();
    test::checkLayout=false;
    test::visibleText.clear();
    assert(hits>=1000 && stops==320);
    std::printf("PASS 96000 panel actions, 48000 layout checks, %u attacks, %u STOP and save checkpoints\n",hits,stops);
}
