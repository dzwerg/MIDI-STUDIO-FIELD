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
        label(10,196,"SEQ PATTERNS   TAPE TAKES   PLAY START   SHIFT + PLAY CONTINUE",Mint,1);
        label(10,208,"REC RECORD   STOP FINISH   SHIFT + STOP PANIC   MIXER TRACKS   1-8 PAGES",Dim,1);
    }
    void help() {
        if (s->setup) {
            if (s->page==Live)
                guide("CHANNEL / CLICK PORT","VELOCITY / CLICK MODE","TRANSPOSE / CLICK LOCAL","TEMPO / CLICK BACK",
                      "VELOCITY ZERO FOLLOWS KEY TOUCH   /   LOCAL OFF DISABLES KEYS",
                      "PORT A USB OR HOST 1   /   B HOST 2","DRUM RETURNS TO LIVE");
            if (s->page==Sequencer) {
                if (!s->section)
                    guide("PATTERN LENGTH","RATE","SWING","PATTERN / CLICK NEXT PAGE",
                          "SHORT PATTERNS RETAIN HIDDEN STEPS","LIFT OR DROP CHANGE PAGE","DRUM RETURNS TO NOTE ENTRY");
                else if (s->section==1)
                    guide("OFFSET / CLICK TIE","PROBABILITY","RATCHETS","TRANSPOSE / CLICK NEXT PAGE",
                          "OFFSET IS A PERCENTAGE OF ONE STEP   /   TIE HOLDS THE LAST NOTES",
                          "LIFT OR DROP CHANGE PAGE","DRUM RETURNS TO NOTE ENTRY");
                else guide("STEP","CC NUMBER","VALUE","GATE / CLICK CC ON OR OFF",
                      "TURN OCHRE OR GRAY TO ENABLE CC FOR THIS STEP","LIFT OR DROP CHANGE PAGE","DRUM RETURNS TO NOTE ENTRY");
            }
            if (s->page==Recorder)
                guide("RECORD MODE","LOOP LENGTH IN BARS","QUANTIZE OR FREE","CHANNEL / CLICK INPUT SOURCE",
                      "REPLACE ASKS BEFORE ERASING   OVERDUB ADDS NOTES   LOOP REPEATS",
                      "STEP RECORDS INTO THE PATTERN   /   FINISH RECORDING BEFORE SETUP",
                      "DRUM RETURNS TO RECORD");
            if (s->page==Editor)
                guide("TOOL / CLICK NOTES OR CC","TRANSPOSE / CLICK UNDO","GRID / CLICK REDO","ZOOM / CLICK APPLY",
                      "MARK MULTIPLE NOTES OR AN ENTIRE CHORD   ALL TOGGLES THE WHOLE TAKE",
                      "COPY, CUT AND PASTE USE THE CURRENT SELECTION OR FOCUSED EVENT",
                      "DRUM RETURNS TO THE PIANO ROLL");
            if (s->page==Arp)
                guide("SWING","TEMPO","TRANSPOSE","VELOCITY / CLICK BACK",
                      "TEMPO IS SHARED   /   OTHER VALUES APPLY TO THIS TRACK",
                      "VELOCITY ZERO FOLLOWS THE KEYS","DRUM RETURNS TO ARP");
            return;
        }
        switch (s->page) {
        case Live:
            guide("CC 1 / SHIFT CHANNEL","CC 2 / CLICK MODE","CC 3 / SHIFT TRANSPOSE","CC 4 / SHIFT TEMPO",
                  "PRESS + TURN TO ASSIGN A CC   /   HOLD BLUE + TURN RED TO BEND",
                  "T1-4 TRACK   ARROWS OCTAVE   MIC SUSTAIN   SYNTH SETUP",
                  "EXIT STUDIO   HOLD SHIFT AND BLUE THEN CLICK RED"); break;
        case TrackList:
            guide("CHANNEL / CLICK MUTE","PORT / CLICK SOLO","SOURCES / CLICK ARM","ARP AND CHORD / CLICK AUTO",
                  "T1-4 SELECT TRACK   /   RED CLICK MAKES REC FOLLOW THAT TRACK",
                  "GRAY ON IN SEQ OR TAKE MEANS THE GLOBAL SWITCH IS OFF",
                  "MIXER OR DRUM RETURNS TO THE PREVIOUS PAGE"); break;
        case Sequencer:
            guide("STEP / CLICK INPUT","VELOCITY / PREVIOUS NOTE","LENGTH / NEXT NOTE","GATE / NEXT PATTERN",
                  "PLAY A KEY TO ADD OR REMOVE   /   CUT STEP   /   LIFT AND DROP COPY",
                  "SHIFT + TURN LENGTH, RATE, SWING, BANK   /   HOLD 2 + 1-8 SELECT STEP",
                  "SYNTH FOR PATTERN, TIMING AND CC   SHIFT + LIFT UNDO"); break;
        case Recorder:
            guide("TRACK / CLICK SETUP","CHANNEL / CLICK AUTO ARM","ARM","THIS TRACK TAKE ON OR OFF",
                  "T1-4 CHOOSE TRACK   REC START   PLAY NOTES   STOP CLOSE   PLAY LISTEN",
                  "GRAY MANUAL ARM   OCHRE CLICK AUTO ARM   SYNTH SETUP   SHIFT + REC OVERDUB",
                  "CUT TWICE CLEAR TAKE   SHIFT + LIFT UNDO   SHIFT + DROP REDO"); break;
        case Editor:
            guide("EVENT / CLICK SELECT","POSITION / CLICK CC","LENGTH / CLICK QUANTIZE","VELOCITY / CLICK ADD",
                  "SHIFT + TURN TIME, PITCH, TRANSPOSE, ZOOM   PRESS BLUE + TURN GRID",
                  "KEYS ADD NOTES   ARROWS SCROLL   LIFT COPY   SHIFT + CUT CUT   DROP PASTE",
                  "SYNTH TOOLS   SHIFT + LIFT UNDO   SHIFT + DROP REDO   SHIFT + RED CHORD"); break;
        case Arp:
            guide("ORDER / CLICK ON OR OFF","RATE / CLICK RESTART","OCTAVES / CLICK ORDER","GATE / CLICK HOLD",
                  "PLAY KEYS TO START   /   HOLD KEEPS NOTES AFTER RELEASE",
                  "SYNTH SETUP FOR SWING, TEMPO, TRANSPOSE AND VELOCITY",
                  "REC CAPTURES THE GENERATED NOTES   /   STOP RELEASES THEM"); break;
        case Chord:
            if (s->chords.learning) {
                guide("TURN LOCKED WHILE LEARNING","TURN LOCKED WHILE LEARNING","TURN LOCKED WHILE LEARNING","CLICK TO SAVE THE SHAPE",
                      "PLAY THE ROOT FIRST AND THEN UP TO 15 MORE KEYS",
                      "RED SAVES TO THE SELECTED SHAPE   DRUM CANCELS",
                      "STORED NOTES ARE RELATIVE TO THE ROOT");
                break;
            }
            guide("SHAPE / CLICK ON OR OFF","VOICE / CLICK REMOVE","INTERVAL / CLICK ADD","TRANSPOSE / CLICK LEARN",
                  "CLICK RED   PLAY ROOT FIRST THEN OTHER NOTES   CLICK RED TO STORE",
                  "DRUM CANCELS LEARNING   LIFT COPY   DROP PASTE   CUT RESET",
                  "2 OPENS STEP ENTRY WITH THE CURRENT CHORD"); break;
        case Routing:
            if (s->router.tab==Channels)
                guide("INPUT / CLICK LEARN","OUTPUT / CLICK INPUT SOURCE","THRU / CLICK TOGGLE","PORT / CLICK OUTPUT ON OR OFF",
                      "T1-4 SELECT TRACK   RED PORT A OR B   LIFT OR DROP CHANGE MIDI PAGE",
                      "CC MAP ASSIGNS CONTROLS   KEYS SPLITS OR LAYERS   PORTS SETS SYNC",
                      "TURN OFF EXTERNAL ECHO BEFORE USING THRU");
            else if (s->router.tab==Controllers)
                guide("SLOT","INPUT CC","OUTPUT CC","SEND VALUE",
                      "CLICK THE KNOB TO LEARN   THEN SEND AN EXTERNAL CC",
                      "DRUM CANCELS LEARN OR RETURNS TO CHANNELS","LIFT OR DROP CHANGE MIDI PAGE");
            else if (s->router.tab==Keyboard)
                guide("LOCAL KEYBOARD","LAYER","FIRST KEY","LAST KEY",
                      "LAYER PLAYS THIS RANGE EVEN WHEN ANOTHER TRACK IS SELECTED",
                      "LOCAL OFF MUTES KEYBOARD INPUT ONLY","LIFT OR DROP CHANGE MIDI PAGE   DRUM BACK");
            else guide("USB OR OS NOTES","TRACK PORT A OR B","SYNC DESTINATION","CLICK RESET COUNTERS",
                      "STOP BEFORE CHANGING GLOBAL OUTPUT OR SYNC",
                      "OS NOTES HAS NO CC, CLOCK OR BEND","LIFT OR DROP CHANGE MIDI PAGE   DRUM BACK");
            break;
        case Projects:
            if (s->midiFiles.visible)
                guide("FILE / CLICK SCAN","IMPORT OR EXPORT","CHANNEL OR SMF TYPE","NUMBER OF BARS",
                      "IMPORT ALL REPLACES THE PROJECT   CHANNEL REPLACES ONE TAKE",
                      "EXPORT WRITES A NEW MIDI FILE","RED RUNS   DRUM BACK   EXPORT ALWAYS USES A NEW FILE");
            else guide("SLOT / CLICK DISK NAME","ACTION / CLICK RAM NAME","NAME POSITION","CHARACTER / CLICK RUN",
                      "STOP FIRST   SAVE WRITES THE CURRENT PROJECT   COPY USES AN EMPTY SLOT",
                      "PREVIOUS OPENS OLDER COPY   RECOVER READS THE INTACT SIDE AFTER DAMAGE",
                      "SYNTH MIDI FILES   RED RUN OR CONFIRM   DRUM CANCEL");
            break;
        default:
            guide("CLOCK IN","CLOCK OUT","TRANSPORT IN","TRANSPORT OUT",
                  "CLICK EACH KNOB TO TOGGLE   SHIFT + TURN SETS TEMPO",
                  "SHIFT + RED CLICK RESTORES AUTO   TRANSPORT OUT FOLLOWS CLOCK OUT",
                  "DRUM OR METRONOME RETURNS TO THE PREVIOUS PAGE"); break;
        }
    }
