#include "game/library_objects.h"
#include <nnsys/snd.h>
typedef unsigned char u8;

extern SndArcStrmPlayer data_021b279c[4];
extern short data_02067604[];

extern void func_02041dd8(SndArcStrmPlayer *player);
extern int NNS_SndStrmStart(SndStrm *strm);
extern void NNSi_SndFaderUpdate(SndFader *fader);
extern int NNSi_SndFaderIsFinished(SndFader *fader);
extern void func_0204003c(SndStrm *strm, int volume);

void NNSi_SndArcStrmMain(void) {
    int i;
    int initial;
    int decibel;
    SndArcStrmPlayer *player =data_021b279c;

    for (i = 0; i < 4; i++, player++) {
        if (player->active) {
            if (player->unk110 == 0) {
                func_02041dd8(player);
            } else {
                if (player->startRequested && player->prepared != 0) {
                    NNS_SndStrmStart(&player->strm);
                    player->playing = 1;
                    player->startRequested = 0;
                }
                if (player->playing) {
                    NNSi_SndFaderUpdate(&player->fader);
                    initial = data_02067604[player->initialVolume];
                    decibel = data_02067604[NNSi_SndFaderGet(&player->fader) >> 8];
                    decibel += initial;
                    if (decibel != player->decibel) {
                        func_0204003c(&player->strm, decibel);
                        player->decibel = decibel;
                    }
                    if (player->fadingOut && NNSi_SndFaderIsFinished(&player->fader)) {
                        func_02041dd8(player);
                    }
                }
            }
        }
    }
}
