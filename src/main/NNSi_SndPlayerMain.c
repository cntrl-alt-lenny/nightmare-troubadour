#include "game/library_objects.h"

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
