#include "../game/sound_handle.h"

typedef struct SndSeqPlayer SndSeqPlayer;

extern void NNSi_SndPlayerStopSeq(SndSeqPlayer *player, int frames);

void func_0203dbfc(SndHandle *handle, int frames) {
    NNSi_SndPlayerStopSeq(handle->player, frames);
}
