#ifndef GAME_OV020_DIALOG_H_
#define GAME_OV020_DIALOG_H_

#include "types.h"
#include "ov020_rewards.h"

typedef struct {
    int active, highlight, label;
    int x, y, tiles;
    int pressTicks, unk1c;
} Ov020DialogButton;            /* 0x20 */

/* Starts at 0x1e8 in the dialogue. The C++ draw method supplies the first word. */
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

typedef struct Ov020Dialog {
    union {
        Ov020Rewards rewards;
        struct {
            int active, mode;
            u32 unk8;
            int unkC;
            int selection, invalid, cancel, index;
            int count, unk24, row, height;
            int fade, unk34, unk38, total;
            int unk40, unk44;
            char pad48[8];
            int cursor, sort;           /* 0x50 */
            union { int *entries; Ov020SortEntry *sorted; };
            Ov020SortEntry *unk5c;
            union { int *unk60; Ov020SortEntry *sorted60; };
            u16 cursorPalette[16];
            union {
                u16 frameRows[4][32];  /* 0x84, one 32-tile screen row each */
                u16 unk84[128];
                struct { char pad84[0x80]; u16 unk104, unk106, unk108, unk10a; };
            };
            int options;                /* 0x184 */
            Ov020DialogButton buttons[3];
            Ov020Slider slider;
        };
    };
} Ov020Dialog;                          /* 0x234 bytes */

extern Ov020Dialog data_ov020_02282c80;

void func_ov020_0225f06c(Ov020Dialog *dialog, int index);

void func_ov020_02262278(Ov020Dialog *dialog);

void func_ov020_02261258(Ov020Dialog *d, int mode, char *text, u32 arg);

void func_ov020_0225ed9c(Ov020Dialog *dialog);

#endif /* GAME_OV020_DIALOG_H_ */
