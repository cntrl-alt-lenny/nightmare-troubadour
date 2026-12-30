#ifndef GAME_DISPLAY_TABLES_H_
#define GAME_DISPLAY_TABLES_H_

#include "game/matrix44.h"

extern const unsigned int gG3dMatColorOwnMasks[8];
extern Matrix44 gG3dPrjMapTexMtx;

/* Each set of banks takes up to two blocks in units of 0x1000 bytes.
 * secondAddr is zero for a single block. */
typedef struct {
    unsigned short firstAddr, secondAddr, firstBlockSize;
} TextureBankLoad;
extern const TextureBankLoad gGxTextureBankLoadTable[16];

#endif
