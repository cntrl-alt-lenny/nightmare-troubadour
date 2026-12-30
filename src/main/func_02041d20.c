#include "game/library_objects.h"
typedef unsigned char u8;

extern void NNS_SndStrmFreeChannel(SndStrm *stream);

void func_02041d20(SndArcStrmPlayer *player) {
    if (player->channelRefs == 0) {
        return;
    }
    player->channelRefs--;
    if (player->channelRefs != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&player->strm);
}
