#include "game/sound.h"
#include <nnsys/fnd_heap.h>

extern void *data_021ab74c;

void func_02032130(SoundStreamPlayer *player) {
    if (player->state) {
        NNS_FndFreeToExpHeap((char *)data_021ab74c, player->state);
        player->state = 0;
    }
    if (player->unk7c) {
        NNS_FndFreeToExpHeap((char *)data_021ab74c, player->unk7c);
        player->unk7c = 0;
    }
    if (player->ringBuffer) {
        NNS_FndFreeToExpHeap((char *)data_021ab74c, player->ringBuffer);
        player->ringBuffer = 0;
    }
    if (player->adpcm) {
        NNS_FndFreeToExpHeap((char *)data_021ab74c, player->adpcm);
        player->adpcm = 0;
    }
}
