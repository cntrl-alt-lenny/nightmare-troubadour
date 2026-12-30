#ifndef GAME_KEYS_H_
#define GAME_KEYS_H_

#include "game/types.h"

typedef struct {
    char unk00[0x38];
    u16 previous, unk3a, unk3c, unk3e;
    char unk40[0x8];
} Keys;

#endif /* GAME_KEYS_H_ */
