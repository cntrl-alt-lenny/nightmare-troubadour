/* Overlay 20 request values. */
#ifndef GAME_OV020_REQUEST_VALUES_H_
#define GAME_OV020_REQUEST_VALUES_H_

#include "game/types.h"

/* This label is 0x1a00 into the duel. The request and reply are eight halfwords each. */
typedef struct {
    u8 pad0[0x5c];
    u16 requestValues[8];
    u16 replyValues[8];
} Ov020_02282a4c;

extern Ov020_02282a4c data_ov020_022803cc;
extern u16 gOv020_RequestValues[8];

#endif
