/* game/ov000_curve.h: the scroll bar of overlay 0, for the pen.
 *
 * It scrolls through `total` lines of which `page` are shown, and has an arrow at both ends. */
#ifndef GAME_OV000_CURVE_H_
#define GAME_OV000_CURVE_H_

typedef struct Ov000Curve {
    unsigned : 1;
    unsigned : 1;
    unsigned : 4;
    unsigned : 9, y : 9, : 8;
    unsigned height : 8, arrowHeight : 8, thumbHeight : 8, : 8;
    unsigned value : 16;            /* 0x08: the first line that is shown */
    unsigned total : 16;
    unsigned page : 8;
    signed : 9;
    unsigned thumbY : 9;
    signed : 4;
    unsigned : 2;
    signed : 4;
    unsigned : 5, : 23;
} Ov000Curve;                       /* 0x14 bytes */

#endif /* GAME_OV000_CURVE_H_ */
