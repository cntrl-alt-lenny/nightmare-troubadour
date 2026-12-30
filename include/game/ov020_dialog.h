#ifndef GAME_OV020_DIALOG_H_
#define GAME_OV020_DIALOG_H_

#include "types.h"

/* Starts at 0x1f8 in the dialogue. The C++ draw method supplies the first word. */
typedef struct {
    void *unk00;
    int x, y;
    int hit, pressed, dragPart, thumbOffset, grabOffset, repeatTicks;
    u8 shown;
    char unk25[3];
    int width, border, thumbSize, trackLength;
    u8 horizontal;
    char unk39[3];
    int top, min, max, pageSize;
} Ov020Slider;

typedef struct Ov020Dialog {
    /* C++ constructs the slider directly. The other views belong to the C callers. */
    struct {
        char unk00[0x30];
        int unk30, height, unk38, unk3c;
        char unk40[0x204];
    };
} Ov020Dialog;

#endif /* GAME_OV020_DIALOG_H_ */
