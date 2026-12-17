    void guide(const char* a,const char* b2,const char* c,const char* d,
               const char* first,const char* second,const char* third) {
        const char* const names[]={"BLUE","OCHRE","GRAY","RED"};
        const char* const actions[]={a,b2,c,d};
        for (int i=0;i<4;++i) {
            label(10,68+i*20,names[i],color(i));
            label(92,68+i*20,actions[i],White);
        }
        box(8,150,464,1,Line);
        label(10,157,first,Gold,1);
        label(10,169,second,White,1);
        label(10,181,third,White,1);
        label(10,196,"1 LIVE   2 SEQ   3 REC   5 ARP   6 CHORD   7 PERFORMANCE",Mint,1);
        label(10,208,"STOP FINISH   SHIFT + STOP PANIC   MIXER TRACKS   HELP TO CLOSE",Dim,1);
    }
    void help() {
        const int page=s->page,mode=s->mode;
        if (s->dj.paused)
            guide("TIME / STEP","-","-","-","KEYS ADVANCE ONE CHORD / RELEASE TO END",
                  "EMPTY STEPS AND RESTS ARE SKIPPED","PLAY RESUMES   STOP LEAVES DJ");
        else if (page==Projects)
            guide("FILE","ACTION","POSITION","CHARACTER / RUN","RED CLICK TO CONFIRM",
                  "TURN TO CANCEL A PROMPT OR PRESS STOP","8 PROJECT   SHIFT + 8 FILES");
        else if (page==Routing && s->router.tab==s->midiSetup()) {
            if (mode==Concert) guide("BARS","FORMAT","-","-","8 EXPORT MIX / PATTERNS / ALL TAKES","0 MERGED   1 MULTITRACK","SHIFT + 4 RETURN");
            else guide("IMPORT CHANNEL","-","-","-","ALL READS THE FIRST PART","SHIFT + 8 FOR FILES","SHIFT + 4 RETURN");
        }
        else if (page==Routing && s->router.tab>=4 && mode==Recorder)
            guide("LOOP BARS","-","-","CLEAR TAKE","RED CLICK NEEDS CONFIRMATION","ARROWS CHANGE PAGE","SHIFT + 4 RETURN");
        else if (page==Routing && s->router.tab>=4) {
            if (s->router.tab==4) guide("LENGTH","RATE","SWING","COPY NEXT OR CLEAR","RED CLICK TO APPLY","ARROWS CHANGE PAGE","SHIFT + 4 RETURN");
            if (s->router.tab==5) guide("MICROTIMING","PROBABILITY","RATCHETS","TIE","RED CLICK TO TOGGLE","ARROWS CHANGE PAGE","SHIFT + 4 RETURN");
            if (s->router.tab==6) guide("TRANSPOSE","CC NUMBER","CC VALUE","NOTE LENGTH / CC","RED CLICK TO TOGGLE CC","ARROWS CHANGE PAGE","SHIFT + 4 RETURN");
        } else if (page==Routing) {
            if (s->router.tab==Channels) guide("IN CH / LEARN","OUT CH / INPUT PORT","THRU","PORT / ENABLE","ARROWS CHANGE PAGE","SHIFT + 4 RETURN","T1-T4 SELECT");
            if (s->router.tab==Controllers) guide("SLOT","SOURCE CC","OUTPUT CC","SEND VALUE","CLICK A COLOR TO LEARN","ARROWS CHANGE PAGE","SHIFT + 4 RETURN");
            if (s->router.tab==Keyboard) guide("LOCAL","LAYER","FIRST KEY","LAST KEY","ARROWS CHANGE PAGE","SHIFT + 4 RETURN","T1-T4 SELECT");
            if (s->router.tab==Monitor) guide("USB / OS","BUS A OR B","SYNC BUS","RESET COUNTERS","ARROWS CHANGE PAGE","SHIFT + 4 RETURN","STOP BEFORE CHANGING PORTS");
        } else if (page==Settings)
            guide("CLOCK IN","CLOCK OUT","TRANSPORT IN","TRANSPORT OUT","SHIFT + TURN TEMPO","SHIFT + RED CLICK AUTO","METRONOME RETURNS");
        else if (page==Concert || page==TrackList)
            guide("MUTE","SOLO","SOURCE / ARM","GENERATOR / AUTO","ONLY PERFORMANCE COMBINES SOURCES","GRAY CLICK MANUAL ARM   RED CLICK AUTO","MIXER TOGGLE OVERVIEW");
        else if (page==Editor && mode==Live && !s->section)
            guide("CC 1","CC 2","CC 3","CC 4","TURN TO ASSIGN","ARROWS TO KEYBOARD","4 RETURN");
        else if (page==Editor && (mode==Live || mode==Concert))
            guide("KEY MODE","VELOCITY","TRANSPOSE","OCTAVE","ZERO VELOCITY FOLLOWS TOUCH",mode==Live?"ARROWS TO CC":"T1-T4 SELECT","4 RETURN");
        else if (page==Editor && mode==Chord)
            guide("SHAPE / RESET","VOICE / REMOVE","INTERVAL / ADD","TRANSPOSE / LEARN","RED THEN PLAY ROOT AND NOTES","RED STORE   4 CANCEL","SHIFT + LIFT COPY   LIFT CUT   DROP PASTE");
        else if (page==Editor && mode==Arp)
            guide("SWING","TEMPO / RESTART","TRANSPOSE","VELOCITY","TURN TO EDIT","OCHRE CLICK RESTART","4 RETURN");
        else if (s->setup)
            guide("TOOL","TRANSPOSE","GRID","ZOOM / APPLY","TURN BLUE TO SELECT","CLICK RED TO APPLY","SHIFT + 4 RETURN");
        else if (page==Editor && s->musicalRoll())
            guide("TIME / MARK","PITCH / LISTEN","LENGTH / GRID","VELOCITY / SET","SHIFT + 4 TOOLS    1 IN    2 OUT    3 LOOP","LIFT CUT    SHIFT + LIFT COPY    DROP PASTE    SCISSORS SPLIT","ARROWS MOVE   SHIFT + ARROWS EVENT   4 RETURN");
        else if (page==Sequencer)
            guide("STEP / INPUT","VELOCITY / VOICE","GATE / DEFAULT","PATTERN","KEYS ADD OR REMOVE NOTES   REC STEP ENTRY",
                  "LIFT CUT   SHIFT + LIFT COPY   DROP PASTE","PLAY AGAIN DJ    SHIFT + 4 TIMING AND CC");
        else if (page==Recorder)
            guide("TIME","MODE","QUANTIZE","ZOOM","REC THEN PLAY THE KEYS","STOP THEN PLAY   PLAY AGAIN DJ","4 EDIT   SHIFT + 4 SETUP");
        else if (page==Arp)
            guide("ORDER","RATE","OCTAVES","GATE / HOLD","PLAY THE KEYS DIRECTLY","RED CLICK HOLD","4 EDIT");
        else if (page==Chord)
            guide("SHAPE","INVERSION","OCTAVE","VELOCITY","PLAY THE KEYS DIRECTLY","4 EDIT AND LEARN","SHIFT + 8 CHORD FILES");
        else guide("CC 1","CC 2","CC 3","CC 4","SHIFT + RED BEND   MIC SUSTAIN","ARROWS OCTAVE","4 EDIT   SHIFT + 4 MIDI SETUP");
    }
