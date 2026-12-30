#ifndef GAME_OAM_BUFFERS_H_
#define GAME_OAM_BUFFERS_H_

#include "sprite_cell.h"

/* Each bank has a sprite owner table, the sprites and an affine matrix owner table. */
typedef struct {
    unsigned short unk00[128];
    Sprite sprites[128];
    unsigned short unk500[32];
} OamBuffers; /* 0x540 bytes */

extern OamBuffers gNNS_G2dOamManagerBuffers[];

#endif
