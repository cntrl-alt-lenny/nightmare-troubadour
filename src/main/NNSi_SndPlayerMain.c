typedef unsigned char u8;

typedef struct {
    int start;
    int target;
    int frame;
    int frameCount;
} SndFader;

typedef struct {
    u8 pad0[0x20];
    u8 volume;
} SndPlayerGroup;

typedef struct {
    void *handle;
    SndPlayerGroup *group;
    u8 pad8[0x14];
    SndFader fader;
    u8 status;
    u8 started;
    u8 paused;
    u8 startPending;
    unsigned int commandTag;
    u8 pad34[8];
    u8 playerNo;
    u8 priority;
    short decibel;
    u8 initialVolume;
    u8 volume;
    u8 pad42[2];
} SndSeqPlayer;

typedef struct {
    void *head;
    void *tail;
    unsigned short count;
    unsigned short linkOffset;
} FndList;

extern FndList gSndSeqPlayerPriorityList;
extern short data_02067604[];

extern int func_0204c2e0(void);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern int SND_IsFinishedCommandTag(unsigned int arg);
extern void ShutdownPlayer(SndSeqPlayer *player);
extern void NNSi_SndFaderUpdate(SndFader *fader);
extern int NNSi_SndFaderGet(SndFader *self);
extern void SND_SetPlayerVolume(int player, int volume);
extern int NNSi_SndFaderIsFinished(SndFader *fader);
extern void ForceStopSeq(SndSeqPlayer *player);
extern void SND_StartPreparedSeq(int player);

void NNSi_SndPlayerMain(void) {
    int playing = func_0204c2e0();
    SndSeqPlayer *player = NNS_FndGetNextListObject(&gSndSeqPlayerPriorityList, 0);
    SndSeqPlayer *next;
    int faded, extra, initial, group;
    int decibel;

    if (player == 0) {
        return;
    }
    do {
        next = NNS_FndGetNextListObject(&gSndSeqPlayerPriorityList, player);
        if (player->started == 0) {
            if (SND_IsFinishedCommandTag(player->commandTag) != 0) {
                player->started = 1;
            }
        }
        if (player->started != 0 && (playing & (1 << player->playerNo)) == 0) {
            ShutdownPlayer(player);
        } else {
            NNSi_SndFaderUpdate(&player->fader);
            extra = data_02067604[player->volume];
            initial = data_02067604[player->initialVolume];
            group = data_02067604[player->group->volume];
            faded = data_02067604[NNSi_SndFaderGet(&player->fader) >> 8];
            decibel = faded + (group + (initial + extra));
            if (decibel < -723) {
                decibel = -723;
            } else if (decibel > 0) {
                decibel = 0;
            }
            if (decibel != player->decibel) {
                SND_SetPlayerVolume(player->playerNo, decibel);
                player->decibel = decibel;
            }
            if (player->status == 2 && NNSi_SndFaderIsFinished(&player->fader) != 0) {
                ForceStopSeq(player);
            }
            if (player->startPending != 0) {
                SND_StartPreparedSeq(player->playerNo);
                player->startPending = 0;
            }
        }
        player = next;
    } while (player != 0);
}
