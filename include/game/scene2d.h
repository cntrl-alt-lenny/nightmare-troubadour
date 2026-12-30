#ifndef GAME_SCENE2D_H_
#define GAME_SCENE2D_H_

#include "game/animation_data.h"
#include "types.h"
#include <nnsys/g2d.h>

/* Registers. REG_DB_ is the sub engine. */
#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG0OFS (*(volatile u32 *)0x04000010)
#define REG_BG1OFS (*(volatile u32 *)0x04000014)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_WIN0H (*(volatile u16 *)0x04000040)
#define REG_WIN0V (*(volatile u16 *)0x04000044)
#define REG_WININ (*(volatile u16 *)0x04000048)
#define REG_WINOUT (*(volatile u16 *)0x0400004a)
#define REG_MOSAIC_OBJ (*(volatile u8 *)0x0400004d)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_POWCNT1 (*(volatile u16 *)0x04000304)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)
#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)
#define REG_DB_WIN0H (*(volatile u16 *)0x04001040)
#define REG_DB_WIN0V (*(volatile u16 *)0x04001044)
#define REG_DB_WININ (*(volatile u16 *)0x04001048)
#define REG_DB_WINOUT (*(volatile u16 *)0x0400104a)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)
#define REG_DB_WIN1H (*(volatile u16 *)0x04001042)
#define REG_DB_WIN1V (*(volatile u16 *)0x04001046)
#define REG_BG2PA (*(volatile u16 *)0x04000020)
#define REG_BG2PD (*(volatile u16 *)0x04000026)
#define REG_BG3PA (*(volatile u16 *)0x04000030)
#define REG_BG3PD (*(volatile u16 *)0x04000036)
#define REG_DB_BG2PA (*(volatile u16 *)0x04001020)
#define REG_DB_BG2PD (*(volatile u16 *)0x04001026)
#define REG_DB_BG3PD (*(volatile u16 *)0x04001036)
#define REG_DB_BG3PA ((void *)0x04001030)
#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)

#define PLANES_MASK 0x1f00                  /* of DISPCNT */
enum { PLANE_BG0 = 1, PLANE_BG1 = 2, PLANE_BG2 = 4, PLANE_BG3 = 8, PLANE_OBJ = 16 };
#define ALL_PLANES (PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ)

#define SPRITE_MAPPING_MASK 0x300010        /* of DISPCNT */
#define SPRITE_MAPPING_1D_128K 0x200010
#define DISPLAY_ON 0x10000                  /* of DISPCNT */
#define WINDOWS_MASK 0xe000                 /* of DISPCNT */
#define WINDOW_EFFECTS 0x20

/* BGCNT: where the tiles (steps of 0x4000) and the map (steps of 0x800) of a layer are. */
#define BGCNT_PRIORITY 3
#define BGCNT_KEEP 0x43                     /* the priority and the mosaic bit */
#define BG_TILES(n) ((n) << 2)
#define BG_MAP(n) ((n) << 8)
#define BG_256_COLOURS 0x80

/* The scroll register of a layer, from a number of pixels. */
#define SCROLL_X(x) ((x) & 0x1ff)
#define SCROLL_Y(y) (((y) << 16) & 0x01ff0000)

#define OBJ_TILES 0x06400000
#define SUB_OBJ_TILES 0x06600000

#define SUB_OAM ((void *)0x07000400)

#define PALETTE_SIZE 0x20                   /* 16 colours */
#define BG_PALETTE(n) ((u16 *)(0x05000000 + (n) * PALETTE_SIZE))
#define OBJ_PALETTE(n) ((u16 *)(0x05000200 + (n) * PALETTE_SIZE))
#define DB_BG_PALETTE(n) ((u16 *)(0x05000400 + (n) * PALETTE_SIZE))
#define DB_OBJ_PALETTE(n) ((u16 *)(0x05000600 + (n) * PALETTE_SIZE))

/* A tile map has 32 columns of 16-bit entries: the tile and its palette. */
#define MAP_COLUMNS 32
#define MAP_PALETTE(n) ((n) << 12)

/* Positions, speeds and times have 12 fraction bits. */
#define FX(n) ((n) << 12)

enum {
    LANGUAGE_JAPANESE, LANGUAGE_ENGLISH, LANGUAGE_GERMAN, LANGUAGE_FRENCH, LANGUAGE_ITALIAN,
    LANGUAGE_SPANISH, LANGUAGES
};

/* Memory and files. */
extern void VBlankIntrWait(void);                /* waits a moment */
extern void func_02006d70(void *block);

#include "exp_heap_allocator.h"

/* Sound */
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);   /* plays a sound effect */

/* Touch screen */
extern void Touch_GetPoint(int *x, int *y);      /* the touched point */
extern u32 Touch_IsHeld(void);                 /* touched now */
extern u32 Touch_IsPressed(void);                 /* touched since the last frame */

enum { ENGINE_MAIN = 1, ENGINE_SUB = 2 };

/* Layers */
enum {
    LAYER_BG0, LAYER_BG1, LAYER_BG2, LAYER_BG3, LAYER_OBJ,
    LAYER_DB_BG0, LAYER_DB_BG1, LAYER_DB_BG2, LAYER_DB_BG3, LAYER_DB_OBJ
};

extern void Layer_SetSpriteMapping(int layer, int mapping);  /* the sprite mapping of LAYER_OBJ or DB_OBJ */

#include "sprite_cell.h"

typedef G2dAnimSequence SpriteSequence;
typedef struct G2dCellBank CellBank;

/* Plays the frames of an animation. */
typedef struct AnimationControl {
    G2dAnimFrame *frame;
    int backwards;
    int active;
    int time;
    int speed;
    int mode;
    SpriteSequence *sequence;
    G2dAnimCallback callback;
} AnimationControl;                 /* 0x2c bytes */

typedef struct CellAnimation {
    AnimationControl control;
    union {
        char *cell;                 /* byte address, some scenes add multiples of CELL_SIZE */
        SpriteCell *currentCell;
    };
    CellBank *cellBank;
    int transferHandle;         /* -1 when there is no cell transfer */
    int transform;
    int scaleX, scaleY;
    short x, y;                     /* 0x44 */
    unsigned short rotZ, unk4a;
    int unk4c[2];
} CellAnimation;                    /* 0x54 bytes */

extern void NNS_G2dInitAnimCtrl(AnimationControl *self); /* initialises */

/* The other way: whole sprite sets, and one list of sprites for each engine. */
typedef struct SpriteFiles {
    union {
        struct { const char *cells, *animations, *picture, *palette; };
        const char *paths[4];
    };
} SpriteFiles;
extern void func_020062a8(int engine);                       /* frees the list */
extern void SpriteList_Send(int engine);                      /* sends the list to the hardware */
extern void SpriteList_Clear(int engine);                      /* empties the list */
/* Frees what that function loaded. */
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);        /* goes to a frame */

/* Texts. A text is drawn into tiles, and the map of the layer shows them. */
typedef struct TextState TextState;
typedef void (*TextDraw)(TextState *text, char *string, char *tiles, int x, int y, int size);
struct TextState {
    u32 width, height;              /* tiles */
    int x, y;                       /* pixels: where the last text ended */
    int advance, lineHeight;        /* 0: the size of the letters */
    int space;
    u32 delay : 8;                  /* frames between two letters; 255: all in one call */
    u32 delayLeft : 8;
    u32 startX : 9, : 7;
    union {
        u32 flags;                  /* 0x20: TEXT_... */
        struct {
            u32 unk20_0 : 9;
            u32 startY : 9;
            u32 size : 4;
            u32 full : 1;           /* there was no room for the next line */
            u32 unk20_23 : 1;
            u32 : 1, : 7;
        };
    };
    struct {
        u32 : 8;
        u32 marginRight : 4, marginBottom : 4, : 1;
        u32 : 4, : 4, : 7;
    };
    char *rest;                     /* 0x28: what is still to be drawn */
    char *tiles;
    TextDraw draw;                  /* 0x30 */
};                                  /* 0x34 bytes */
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);  /* 16 steps between two colours */
extern void Text_InitArea(TextState *text, int width, int height);  /* starts an area of tiles */
extern void Text_SetWidthModeForLanguage(int language);        /* select half width for Western languages */
extern int Text_IsFinished(TextState *text);      /* nothing is left to draw */
/* Writes the map for a text: its tiles in order, from the given one. */
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
/* The outline uses the shadow colour. */
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
/* A text that is drawn letter by letter: preparing it, its delay, and one frame of it. */
extern void Text_StartTyping(TextState *text, char *string, char *tiles, int x, int y, int size,
    TextDraw draw);
extern u32 Text_IsFull(TextState *text);                  /* is it full? */
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);

struct CardFiles;
extern char *GameText_Get(int id);             /* a text of the game */

/* Screens and video memory */
extern void VBlank_SetCallback(void (*callback)(void));  /* called at each vertical blank */
extern void VBlank_ClearCallback(void);                /* no longer */
extern void Screen_Reset(void);                /* resets the video memory and the scrolling */
/* Here and for G2x_SetBlendAlpha_, reg is &REG_BLDCNT or &REG_DB_BLDCNT. Fades some layers, -16
 * (black) to 16 (white). */
extern void G2x_SetPlaneBrightness(volatile u16 *reg, int planes, int brightness);
extern void Vram_EndSpritePaletteLoad(void);                /* ends what GX_BeginLoadOBJExtPltt began */

#define REG_WIN1H (*(volatile u16 *)0x04000042)
#define REG_WIN1V (*(volatile u16 *)0x04000046)
#define BG_VRAM 0x06000000
#define SUB_BG_VRAM 0x06200000

#define REG_DB_BG2PA_PAIR (*(volatile u32 *)0x04001020)
#define REG_DB_BG2PC_PAIR (*(volatile u32 *)0x04001024)
#define REG_DB_BG2X (*(volatile u32 *)0x04001028)
#define REG_DB_BG2Y (*(volatile u32 *)0x0400102c)
#define REG_DB_BG3PA_PAIR (*(volatile u32 *)0x04001030)
#define REG_DB_BG3PC_PAIR (*(volatile u32 *)0x04001034)
#define REG_DB_BG3X (*(volatile u32 *)0x04001038)
#define REG_DB_BG3Y (*(volatile u32 *)0x0400103c)
#define VRAM_LCDC ((void *)0x06800000)
#define MAIN_OAM ((void *)0x07000000)
#endif /* GAME_SCENE2D_H_ */
