#include "game/types.h"

/* game/ov000_curve.h: the scroll bar of overlay 0, for the pen.
 *
 * It scrolls through `total` lines of which `page` are shown, and has an arrow at both ends. */
#ifndef GAME_OV000_CURVE_H_
#define GAME_OV000_CURVE_H_

typedef struct Ov000Curve {
    unsigned active : 1;            /* takes input */
    unsigned shown : 1;             /* set, but nothing here reads it */
    unsigned dragging : 4;          /* 1: the pen holds the thumb */
    unsigned x : 9, y : 9, width : 8;
    unsigned height : 8, arrowHeight : 8, thumbHeight : 8, : 8;
    unsigned value : 16;            /* 0x08: the first line that is shown */
    unsigned total : 16;
    unsigned page : 8;
    signed grip : 9;                /* from the pen to the top of the thumb */
    unsigned thumbY : 9;
    signed action : 4;              /* the part being touched, or SCROLL_NOTHING */
    unsigned : 2;
    signed touched : 4;             /* 0x10: the part where the pen came down */
    unsigned repeat : 5, : 23;      /* frames, for repeating a part that stays touched */
} Ov000Curve;                       /* 0x14 bytes */

extern void func_ov000_021b671c(Ov000Curve *bar);
extern int func_ov000_021b6a78(Ov000Curve *bar, u32 x, u32 y);
extern void func_ov000_021b6b34(Ov000Curve *bar);
extern void func_ov000_021b6b54(Ov000Curve *bar);
extern void func_ov000_021b6b8c(Ov000Curve *bar);
extern void func_ov000_021b6ba0(Ov000Curve *bar);
extern void func_ov000_021b6bc0(Ov000Curve *bar, int value);
extern u32 func_ov000_021b6bc8(Ov000Curve *bar);
extern void func_ov000_021b6bd0(Ov000Curve *flags, u32 value);
extern u32 func_ov000_021b6bf8(Ov000Curve *flags);
extern int func_ov000_021b6c60(Ov000Curve *bar);
extern u32 func_ov000_021b6cbc(Ov000Curve *bar);
extern void func_ov000_021b6ccc(Ov000Curve *bar, int x, int y, int width, int height, int arrowHeight,
    int thumbHeight, int total, int page);

#endif /* GAME_OV000_CURVE_H_ */
