#ifndef GAME_TOUCH_H_
#define GAME_TOUCH_H_

#include "types.h"

/* Each sample shifts the press history left. A set bit records the start of a touch. */
typedef struct {
    int x, y, unk08, unk0c;
    int startX, startY, unk18, unk1c;
    u32 unk20;
    int unk24;
    u32 : 1, : 1, : 1, : 1, : 28;
} TouchState;                       /* 0x2c bytes */
extern TouchState gTouchState;

extern void Touch_GetStartPoint(int *x, int *y);

#endif /* GAME_TOUCH_H_ */
