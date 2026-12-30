#include "../game/library_objects.h"
#include <nnsys/snd.h>
typedef unsigned char u8;

extern SndArcStrmPlayer data_021b06e0[4];
extern short data_020669cc[];

extern void func_0204090c(SndArcStrmPlayer *player);
extern int NNS_SndStrmStart(SndStrm *strm);
extern void NNSi_SndFaderUpdate(SndFader *fader);
extern int NNSi_SndFaderIsFinished(SndFader *fader);
extern void func_0203de98(SndStrm *strm, int volume);

void NNSi_SndArcStrmMain(void) {
    int i;
    int initial;
    int decibel;
    SndArcStrmPlayer *player =data_021b06e0;

    for (i = 0; i < 4; i++, player++) {
        if (player->active) {
            if (player->unk110 == 0) {
                func_0204090c(player);
            } else {
                if (player->startRequested && player->prepared != 0) {
                    NNS_SndStrmStart(&player->strm);
                    player->playing = 1;
                    player->startRequested = 0;
                }
                if (player->playing) {
                    NNSi_SndFaderUpdate(&player->fader);
                    initial = data_020669cc[player->initialVolume];
                    decibel = data_020669cc[NNSi_SndFaderGet(&player->fader) >> 8];
                    decibel += initial;
                    if (decibel != player->decibel) {
                        func_0203de98(&player->strm, decibel);
                        player->decibel = decibel;
                    }
                    if (player->fadingOut && NNSi_SndFaderIsFinished(&player->fader)) {
                        func_0204090c(player);
                    }
                }
            }
        }
    }
}
