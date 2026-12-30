#ifndef GAME_OV020_DIALOG_H_
#define GAME_OV020_DIALOG_H_

#include "types.h"
#include "ov020_rewards.h"

typedef struct {
    int active, highlight, unk08;
    int x, y, unk14;
    int pressTicks, unk1c;
} Ov020DialogButton;            /* 0x20 */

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

/* Sorting temporarily uses the high half of each display entry. */
typedef union {
    u32 unk00;
    struct { u16 unk00_b, unk02;};
} Ov020SortEntry;

typedef struct Ov020ListView {
    int active, mode;
    char unk08[0x18];
    int index, count, unk28;
    char unk2c[0x3c];
    Ov020SortEntry *entries, *unk6c, *unk70;
    char unk74[0x1d0];
} Ov020ListView;

typedef struct Ov020Dialog {
    /* C++ constructs the slider directly. The other views belong to the C callers. */
    union {
        Ov020ListView unk00;
        Ov020Rewards unk00_b;
        struct {
            int active, mode;
            char unk08[0xc];
            int selection, invalid, unk1c;
            int index, count, unk28, unk2c;
            int row, height, fade, unk3c;
            int unk40, unk44, unk48, total;
            char unk50[0x10];
            int cursor, unk64;           /* cursor 0 for cards, 1 for choices, 2..9 for sorting */
            int *entries;               /* 0x68, display order to list index */
            char unk6c[0x8];
            u16 cursorPalette[16];     /* 0x74 */
            union {
                char unk94[0x100];
                u16 unk94_b[128];
                u16 unk94_c[128];
                int frameRows[3][16];
            };
            int unk194;
            Ov020DialogButton buttons[3];
            Ov020Slider unk1f8;
        };
    };
} Ov020Dialog;

#endif /* GAME_OV020_DIALOG_H_ */
