#include "game/sound_load.h"
typedef struct {
    char pad0[0xac];
    unsigned short unkac;
} StreamPlayer;

typedef struct {
    unsigned int unk0;
} StrmInfo;

extern void *NNS_SndArcGetStrmInfo(int idx);

int func_020316b0(StreamPlayer *player) {
    StrmInfo *info;
    SoundBlock *block;

    info = NNS_SndArcGetStrmInfo(player->unkac);
    if (info == 0) {
        return 0;
    }
    block = func_0202fa88(info->unk0);
    if (block == 0) {
        return 0;
    }
    return block->unk19 == 1;
}
