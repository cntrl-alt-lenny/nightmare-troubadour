#include "game/sound.h"
extern SoundStreamPlayer data_021ad2a4[];

static inline int GetReserveLevel(SoundStreamPlayer *player) {
    int level;

    if (!(player->flags & 0x8000)) {
        return 0;
    }
    if (player->flags & 0x2000) {
        return 0x20;
    }
    if (player->flags & 2) {
        return 0x20;
    }
    level = player->cursors[0].blockCount - player->cursors[1].blockCount;
    if (level < 0) {
        level = 0;
    }
    if (player->sampleBytes == 1) {
        level <<= 1;
    }
    if (player->channelCount == 1) {
        level <<= 1;
    }
    return level;
}

int func_02031958(void) {
    int i;
    int min;
    int count;
    SoundStreamPlayer *player = data_021ad2a4;
    int level;

    count = 0;
    min = 0x10;
    for (i = 0; i < 8; i++, player++) {
        if (player->flags & 0x8000) {
            level = GetReserveLevel(player);
            if (level < min) {
                min = level;
            }
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    if (min <= 0) {
        return 4;
    }
    if (min >= 0x10) {
        return 1;
    }
    if (min >= 8) {
        return 2;
    }
    return 3;
}
