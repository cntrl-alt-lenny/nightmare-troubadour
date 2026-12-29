#ifndef GAME_KEYS_H_
#define GAME_KEYS_H_

#include "game/types.h"

typedef struct {
    char pad00[0x50];
    u16 previous, held, pressed, repeated;
    u16 repeatedFast;
    u16 repeatFrames, fastFrames;
    u8 fastDelay, fastInterval;
} Keys;

#endif /* GAME_KEYS_H_ */
