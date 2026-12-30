#include "../game/library_objects.h"
#include <nnsys/snd.h>
typedef unsigned char u8;

extern SndArcStrmPlayer data_021b05e0[4];
extern short data_0206698c[];

extern void func_020408cc(SndArcStrmPlayer *player);
extern int NNS_SndStrmStart(SndStrm *strm);
extern void NNSi_SndFaderUpdate(SndFader *fader);
extern int NNSi_SndFaderIsFinished(SndFader *fader);
extern void func_0203de58(SndStrm *strm, int volume);

void NNSi_SndArcStrmMain(void) {
    int i;
    int initial;
    int decibel;
    SndArcStrmPlayer *player =data_021b05e0;

    for (i = 0; i < 4; i++, player++) {
        if (player->active) {
            if (player->unk110 == 0) {
                func_020408cc(player);
            } else {
                if (player->startRequested && player->prepared != 0) {
                    NNS_SndStrmStart(&player->strm);
                    player->playing = 1;
                    player->startRequested = 0;
                }
                if (player->playing) {
                    NNSi_SndFaderUpdate(&player->fader);
                    initial = data_0206698c[player->initialVolume];
                    decibel = data_0206698c[NNSi_SndFaderGet(&player->fader) >> 8];
                    decibel += initial;
                    if (decibel != player->decibel) {
                        func_0203de58(&player->strm, decibel);
                        player->decibel = decibel;
                    }
                    if (player->fadingOut && NNSi_SndFaderIsFinished(&player->fader)) {
                        func_020408cc(player);
                    }
                }
            }
        }
    }
}
