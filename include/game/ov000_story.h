#ifndef GAME_OV000_STORY_H_
#define GAME_OV000_STORY_H_

#include "game/animation_bank.h"
#include "game/scene2d.h"
#include "game/ov000_curve.h"
#include <nitro/vec.h>
#include "game/types.h"
#include "game/angle_tables.h"
#include "ov000_core.h"

typedef long long s64;
#define FX_MUL(a, b) ((int)(((s64)(a) * (b) + 0x800) >> 12))
/* Fx_Divide  a / b with 12 fraction bits */
extern int FX_Sqrt(int value);
extern int VEC_Distance(Vec3 *a, Vec3 *b);
extern int VEC_Mag(Vec3 *vector);

/* Sine and cosine of 4,096 angles, 12 fraction bits. An angle of 0x10000 is a turn. */
#define SINE(angle) gSinCosTable[((angle) >> 4) * 2]

#define REG_WIN1H (*(volatile u16 *)0x04000042)
#define REG_WIN1V (*(volatile u16 *)0x04000046)
#define REG_DB_WIN1H (*(volatile u16 *)0x04001042)
#define REG_DB_WIN1V (*(volatile u16 *)0x04001046)

/* The two screens. */
typedef struct {
    short left, top, right, bottom; /* pixels */
} ScreenRect;
typedef struct {
    u32 : 5;
    u32 : 1, : 26;
} WindowPlanes;
typedef struct {
    ScreenRect rect;
    WindowPlanes planes;
} ScreenWindow;                     /* 0xc bytes */
typedef struct {
    u32 : 7, : 7;
    u32 : 1;
    u32 : 1;
    u32 : 5, : 5, : 6;
    u32 : 10, : 22;
    u32 brightPlanes : 8;
    u32 brightChanged : 1;
    u32 : 1;
    s32 : 6, : 6;
    u32 : 10;
    u32 planes : 8, : 8, : 16;   /* 0x0c: that are shown */
    ScreenWindow unk10[2];
    u32 : 3;
    u32 : 3;
    u32 : 5, : 21;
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

/* The back button of a menu: tables with one button each. The numbers behind them are not used. */
#define BACK_BUTTONS 1

/* A text on sprites, in one row or more */
typedef struct {
    Vec3 unk00;
    char *unk0c;
    u32 unk10;
    TextDraw unk14;
    int unk18;
    u32 : 1;
    u32 : 1;
    u32 : 4;
    u32 : 6, : 6;
    u32 : 6;
    u32 : 6;
    u32 : 2;
    u32 : 4, : 4, : 4;
    u32 : 2, : 18;
} Label;                            /* 0x24 bytes */

#define EXPRESSIONS 8
enum { PART_PERSON, PART_EYES, PART_MOUTH, PARTS };         /* three sprites for each */
#include "sprite_palette.h"
typedef struct Portrait {
    char unk00[0x8];
    CellAnimation *sprites[EXPRESSIONS * PARTS];            /* 0x08 */
    char unk68[0x18];
    int x, y;                       /* 0x80: from the middle of the screen, 12 fraction bits */
    int startX, startY, deltaX, deltaY;                     /* of a move */
    struct {
        u32 : 8;
        u32 expression : 4;
        u32 : 5;
        u32 : 2, : 5;
        u32 : 1;
        u32 talking : 1;        /* the mouth moves */
        u32 blinking : 1;       /* and the eyes do */
        u32 : 1;
        u32 animated : 1;       /* its animations run */
        u32 : 1;
        u32 : 1, : 1;
    };
    u32 moveTime : 8, moveLength : 8;       /* frames */
    u32 : 16;
} Portrait;                         /* 0xa0 bytes */
extern int Ov000_IsPortraitMoving(Portrait *portrait);
extern void Ov000_SetExpression(Portrait *portrait, u32 expression);
extern void Ov000_UpdatePortrait(Portrait *portrait);
extern void Ov000_SetPortraitPosition(Portrait *portrait, int x, int y);
extern void Ov000_MovePortrait(Portrait *portrait, int x, int y, int frames);

/* The scripts, /BSC/*.bysc: programs for a small stack machine, as from a compiler like that of
 * PL/0. They call the commands below by number; the game has the names of those as well. */
typedef struct {
    char unk00[0xc];
} Instruction;

typedef struct {
    int unk00[5];
    Instruction *unk14;
    int unk18, unk1c;
    char *unk20;
    int unk24[2];
    int unk2c;
    int unk30;
    u32 : 10;
    u32 : 8;
    u32 : 1;
    u32 : 1, : 1;
    u32 : 2;
    s32 : 8;
    u32 : 1;
    s32 : 8;
    s32 : 8, : 8;
    u32 : 8;
    u32 : 8;
    u32 : 1, : 2;
    u32 : 1;
    u32 : 8;
    u32 : 8, : 4;
    u32 : 8, : 8, : 8;
    u32 : 8;
    u32 : 4;
    u32 : 2, : 26;
    int unk48;
} ScriptState;                      /* 0x4c bytes */
#define STACK_SIZE 2000
typedef struct {
    int unk00[STACK_SIZE];
    ScriptState state;              /* 0x1f40 */
} Script;

extern void OS_Halt(void);

typedef struct {
    char unk00[0x18];
    int phase;                      /* 0x18: of the colours, FX(...) */
    u32 unk1c;
    u32 : 4;
    u32 : 8;
    u32 : 8, : 8, : 4;
    u32 : 5;
    u32 : 8, : 8, : 5;
    u32 : 4, : 2;
    u32 : 8, : 8, : 5, : 4, : 7;
    union {
        struct {
            u32 : 8;
            u32 : 4;
            u32 : 1, : 8;
            u32 : 1;
            u32 : 1;
            u32 : 1, : 8;
        };
        u32 unk2c;
    };
} Background;                       /* 0x30 bytes */

struct GraphicsFile;

enum { ICON_TOUCH = 1, ICON_FINGER = 2, ICONS = 8 };       /* "touch the screen"; it points down */
#define WINDOW_BUTTONS 8
typedef struct Point {
    int unk00, unk04;
} Point;
typedef struct {
    AnimationBank *unk00;
    CellBank *unk04;
    CellAnimation *unk08[ICONS];
    void *unk28[2];
    AnimationBank *unk30;
    CellBank *unk34;
    int unk38[2];
    CellAnimation *unk40[2];
    CellAnimation *unk48[WINDOW_BUTTONS];
    void *unk68[2];
    int unk70[2];
    Label unk78;
    char unk9c[0xa8];
    Point unk144, unk14c;
    Ov000Button unk154[BACK_BUTTONS];
    int unk168;
    void (*unk16c)(int size);
    int (*unk170)(void);
    void (*unk174)(void);
    TextState unk178, unk1ac, unk1e0, unk214;
    int unk248;
    char *unk24c, *unk250;
    char *unk254, *unk258;
    void *unk25c, *unk260;
    int unk264;
    int unk268;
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
        u32 phase : 8, : 1;
    };
    struct {
        u32 : 8;
        u32 : 1;
        u32 : 1;
        u32 : 1;
        u32 waitsForKey : 1;
        u32 choice : 4;         /* from 1 */
        u32 : 8;
        u32 menuPhase : 8;      /* MENU_PHASE_... */
    };
    u32 : 1;
    u32 open : 1;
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
    char unk08[0x2ac];
} Story;                            /* 0x2b4 bytes */

#endif /* GAME_OV000_STORY_H_ */
