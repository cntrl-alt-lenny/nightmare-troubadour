#ifndef GAME_OV020_DIALOG_H_
#define GAME_OV020_DIALOG_H_

#include "ov020_choice_ids.h"
#include "ov020_screen.h"
#include "types.h"
#include "ov020_rewards.h"

enum {
    DIALOG_TEXT_LAYER = 1 << 2,
    DIALOG_FRAME_LAYER = 1 << 3,
    DIALOG_LAYERS = DIALOG_TEXT_LAYER | DIALOG_FRAME_LAYER,
    DIALOG_PRESS_TICKS = 16,
    DIALOG_INPUT_DELAY = 16,
    DIALOG_TEXT_FADE = 8,
    DIALOG_VISIBLE_CARDS = 6,
    DIALOG_PHASE_BUTTON = 15,
    DIALOG_PREVIOUS = 16,
    DIALOG_NEXT = 17
};

typedef struct {
    int active, highlight, label;
    int x, y, tiles;
    int pressTicks, value;
} Ov020DialogButton;            /* 0x20 */

typedef struct {
    const char *name;
    int palette;
} Ov020ButtonKind;

/* Starts at 0x1f8 in the dialogue. The C++ draw method supplies the first word. */
#ifdef __cplusplus
struct Control {
    virtual void draw();
    int x, y;
};
struct Slider : Control {
    virtual void draw();
#else
typedef struct {
    void *vtable;
    int x, y;
#endif
    int hit, pressed, dragPart, thumbOffset, grabOffset, repeatTicks;
    u8 shown;
    char pad25[3];
    int width, border, thumbSize, trackLength;
    u8 horizontal;
    char pad39[3];
    int top, min, max, pageSize;
#ifdef __cplusplus
};
typedef Slider Ov020Slider;
#else
} Ov020Slider;
#endif

/* Sorting temporarily uses the high half of each display entry. */
typedef union {
    u32 word;
    struct { u16 value, key; };
} Ov020SortEntry;

typedef struct Ov020ListView {
    int active, mode;
    char pad8[0x18];
    int index, count, scroll;
    char pad2C[0x38];
    int sort;
    Ov020SortEntry *entries, *scratch, *cardIds;
    char pad74[0x184];
    Ov020Slider slider;
} Ov020ListView;

typedef struct Ov020Dialog {
#ifndef __cplusplus
    /* C++ constructs the slider directly. The other views belong to the C callers. */
    union {
        Ov020ListView list;
        Ov020Rewards rewards;
        struct {
#endif
            int active, mode;
            u32 bits;                   /* Depends on the prompt. */
            int mask;
            u32 choice;
            int selection, invalid, cancel;
            int index, count, scroll, previousScroll;
            int row, height, fade, showResultScroll;
            int cycleChoices, closing, opening, total;
            int scrollHoldFrames, delay;
            char pad58[8];
            int cursor, sort;           /* cursor 0 for cards, 1 for choices, 2..9 for sorting */
            int *entries;               /* 0x68, display order to list index */
            int unk6C;                  /* list.scratch in the sorting view */
            int *cardIds;                /* 0x70, declaration lists use IDs directly */
            u16 cursorPalette[16];     /* 0x74 */
            union {
                char work[0x100];       /* 0x94 */
                u16 ids[128];
                u16 ritualTiles[128];
                int frameRows[3][16];
            };
            int options;                /* 0x194 */
            Ov020DialogButton buttons[3];
            Ov020Slider slider;         /* 0x1f8 */
#ifndef __cplusplus
        };
    };
#endif
} Ov020Dialog;

#endif /* GAME_OV020_DIALOG_H_ */
