#include <nnsys/snd_arc_info.h>
#include "../game/sound.h"

extern SoundBlock *func_02030798(SoundLoadRequest *request, int bankNo, int waveArcNo, int flags);
extern void *func_02030644(int fileId, int type, int flags);

/* Loads the wave archives of a bank into a request. Returns 0 on failure. */
int Sound_LoadBankWaveArchives(SoundLoadRequest *request, int bankNo, int flags) {
    int i;
    SoundBankInfo *bankInfo;

    bankInfo = NNS_SndArcGetBankInfo(bankNo);
    if (bankInfo == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        SoundWaveArcInfo *waveArcInfo;
        if (bankInfo->waveArcNo[i] == 0xffff) {
            continue;
        }
        waveArcInfo = NNS_SndArcGetWaveArcInfo(bankInfo->waveArcNo[i]);
        if (waveArcInfo == 0) {
            return 0;
        }
        if (waveArcInfo->flags & 1) {
            if (func_02030798(request, bankNo, bankInfo->waveArcNo[i], flags) == 0) {
                return 0;
            }
        } else {
            if (func_02030644(waveArcInfo->fileId, SOUND_BLOCK_TYPE_WAVEARC, flags) ==
                0) {
                return 0;
            }
        }
    }
    return 1;
}
