#ifndef GAME_OV000_STORY_H_
#define GAME_OV000_STORY_H_

#include "game/scene2d.h"
#include "game/ov000_curve.h"
#include <nitro/vec.h>
#include "game/types.h"
#include "game/angle_tables.h"
#include "game/animation_bank.h"

typedef long long s64;
#define FX_MUL(a, b) ((int)(((s64)(a) * (b) + 0x800) >> 12))
/* Fx_Divide  a / b with 12 fraction bits */
extern int FX_Sqrt(int value);
extern int VEC_Distance(Vec3 *a, Vec3 *b);
extern int VEC_Mag(Vec3 *vector);

/* Sine and cosine of 4,096 angles, 12 fraction bits. An angle of 0x10000 is a turn. */
#define SINE(angle) gSinCosTable[((angle) >> 4) * 2]
#define COSINE(angle) gSinCosTable[((angle) >> 4) * 2 + 1]

#define REG_WIN1H (*(volatile u16 *)0x04000042)
#define REG_WIN1V (*(volatile u16 *)0x04000046)
#define REG_BLDALPHA (*(volatile u16 *)0x04000052)
#define REG_DB_WIN1H (*(volatile u16 *)0x04001042)
#define REG_DB_WIN1V (*(volatile u16 *)0x04001046)
#define REG_DB_BLDALPHA (*(volatile u16 *)0x04001052)

/* The two screens. */
typedef struct {
    short left, top, right, bottom; /* pixels */
} ScreenRect;
typedef struct {
    u32 inside : 5;                 /* the planes that are seen in the window */
    u32 changed : 1, : 26;
} WindowPlanes;
typedef struct {
    ScreenRect rect;
    WindowPlanes planes;
} ScreenWindow;                     /* 0xc bytes */
typedef struct {
    u32 blendFirst : 8, blendSecond : 8;    /* planes */
    u32 blendChanged : 1;
    u32 firstWeight : 5, secondWeight : 5, : 5;
    u32 lastWeights : 10, : 22;     /* 0x04: as they were last written to the register */
    u32 brightPlanes : 8;
    u32 brightChanged : 1;
    s32 brightness : 6, lastBrightness : 6;
    u32 : 11;
    u32 planes : 8, lastPlanes : 8, : 16;   /* 0x0c: that are shown */
    ScreenWindow windows[2];
    u32 windowMode : 3;             /* 0x28: which windows are on */
    u32 lastWindowMode : 3;
    u32 outside : 5, : 21;          /* the planes that are seen outside the windows */
} ScreenState;                      /* 0x2c bytes */
/* The fade of both screens */
typedef struct {
    u32 left : 8;                   /* 255 to 0 */
    u32 out : 2;
    u32 white : 2;
    u32 step : 8, : 12;             /* for each frame */
} Fade;
typedef struct {
    ScreenState states[2];
    Fade fade;
} Screens;                          /* 0x5c bytes */
extern Screens gOv000_Screens;
/* Two parts of it that have a label of their own: the fade, and the states from `windows` on. */
extern Fade gOv000_Fade;
extern struct {
    ScreenWindow windows[2];
    int unk18[5];
} gOv000_ScreenWindows[2];
extern void Ov000_WriteScreenWindow(int screen, int window, int inside, int outside);
extern void Ov000_UpdateFade(void);

/* The scroll bar */
extern u32 Ov000_FindScrollValue(Ov000Curve *bar);

#define EXPRESSIONS 8
enum { PART_PERSON, PART_EYES, PART_MOUTH, PARTS };         /* three sprites for each */
#include "sprite_palette.h"
typedef struct Portrait {
    AnimationBank *animations;
    CellBank *cells;
    CellAnimation *sprites[EXPRESSIONS * PARTS];            /* 0x08 */
    void *loaded[2];                /* 0x68 */
    void *coloursFile;
    SpritePalette *colours;
    int pictureOffset, paletteOffset;                       /* 0x78 */
    int x, y;                       /* 0x80: from the middle of the screen, 12 fraction bits */
    int startX, startY, deltaX, deltaY;                     /* of a move */
    struct {
        u32 : 8;
        u32 expression : 4;
        u32 layer : 5;          /* LAYER_... of the sprites */
        u32 priority : 2, order : 5;
        u32 extendedPalette : 1;
        u32 talking : 1;        /* the mouth moves */
        u32 blinking : 1;       /* and the eyes do */
        u32 shown : 1;
        u32 animated : 1;       /* its animations run */
        u32 separateColours : 1;        /* they go to video memory in the vertical blank */
        u32 : 1, : 1;
    };
    u32 moveTime : 8, moveLength : 8;       /* frames */
    u32 paletteSize : 16;
} Portrait;                         /* 0xa0 bytes */
typedef struct {
    char unk00[0x20];
} PortraitFormats;
extern int Ov000_IsPortraitMoving(Portrait *portrait);
extern void Ov000_SetExpression(Portrait *portrait, u32 expression);
extern void Ov000_UpdatePortrait(Portrait *portrait);
extern void Ov000_SetPortraitPosition(Portrait *portrait, int x, int y);
extern void Ov000_MovePortrait(Portrait *portrait, int x, int y, int frames);

extern void OS_Halt(void);

typedef struct {
    void *unk00;
    void *backFile;
    u16 *backColours;               /* 0x08: as they are in the file */
    int unk0c[3];
    int phase;                      /* 0x18: of the colours, FX(...) */
    u32 unk1c;
    u32 : 4;
    u32 : 8;
    u32 : 8, : 8, : 4;
    u32 : 5;
    u32 : 8, : 8, : 5;
    u32 : 4, : 2;
    u32 : 8, : 8, : 5, : 4, : 7;
    struct {
        u32 wipeTime : 8;       /* 0x2c: 255 to 0 */
        u32 wipePattern : 4;    /* WIPE_... */
        u32 wipeUncovers : 1, : 8;
        u32 backColoursWaiting : 1;     /* for the vertical blank */
        u32 : 1;
        u32 : 1, : 8;
    };
} Background;                       /* 0x30 bytes */

struct GraphicsFile;

/* Colours with 5 bits for red, green and blue, and with components from 0 to FX(255) */
static inline void SplitColour(u16 colour, int *r, int *g, int *b) {
    *r = colour & 31;
    *g = (colour >> 5) & 31;
    *b = (colour >> 10) & 31;
}
static inline int ExpandColour(int value) {
    return (value << 12) * 255 / 31;
}
#define COMPONENT(n) (((n) * 31 / 255 >> 12) & 31)
#define JOIN_COLOUR(r, g, b) \
    (COMPONENT(r) | ((u16)(COMPONENT(b) << 10) | (COMPONENT(g) << 5)))

typedef struct Point {
    int x, y;                       /* 12 fraction bits */
} Point;
typedef struct {
    char unk00[0x178];
    TextState unk178, textState, unk1e0, unk214;
    int unk248;
    char *unk24c, *unk250;
    char *unk254, *unk258;
    void *unk25c, *unk260;
    int unk264;
    int unk268;
    union {
        struct {
            u32 : 4;
            u32 : 1;
            u32 : 1, : 1;
            u32 : 2;
            u32 : 2;
            u32 : 1;
            u32 : 1;
            u32 : 8;
            u32 : 2;
            u32 : 8, : 1;
        };
        u32 unk26c;
    };
    struct {
        u32 : 8;
        u32 : 1;
        u32 hurry : 1;          /* a letter in every frame */
        u32 : 1;
        u32 waitsForKey : 1;
        u32 choice : 4;         /* from 1 */
        u32 : 8;
        u32 menuPhase : 8;      /* MENU_PHASE_... */
    };
    u32 loaded : 1;                 /* 0x274 */
    u32 : 1;
    u32 : 4;
    u32 : 1;
    u32 : 3;
    u32 : 3;
    u32 : 1;
    u32 : 8;
    u32 : 8, : 2;
    u32 : 8, : 8;
    u32 : 1, : 15;
} StoryWindow;                      /* 0x27c bytes */

typedef struct {
    u8 unk00;
    char unk01[3];
    s32 : 4, : 4, : 24;
    Background unk08;
    StoryWindow window;             /* 0x38 */
} Story;                            /* 0x2b4 bytes */

/* The pictures for wipes, by pattern. */
#define WIPE_PATTERNS 6
typedef struct {
    const char *paths[WIPE_PATTERNS];
} WipeFiles;

extern Portrait data_ov000_0225d094[];

extern void func_ov000_021c1894(Portrait *portrait);

extern void func_ov000_021c197c(Portrait *portrait, char **paths, int paletteSize);

#endif /* GAME_OV000_STORY_H_ */
