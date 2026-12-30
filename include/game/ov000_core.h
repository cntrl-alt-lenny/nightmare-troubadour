/* game/ov000_core.h: overlay 0, the story base: event scripts, portraits, menus. The scenes that
 * run on top of it (the player's room and the map) call these functions. */
#ifndef GAME_OV000_CORE_H_
#define GAME_OV000_CORE_H_

#define PLANES_AND_BACKDROP 63
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
/* The brightness of some planes, -16 (black) to 16 (white). With all planes it is that of the whole
 * screen, and the blending below goes on. */
extern void Ov000_AddBrightPlanes(int screen, int planes);
extern void Ov000_SetBrightness(int screen, int brightness);
/* Blends the planes `first` with those of `second` that are behind them; weights are 0 to 16. */
extern void Ov000_SetBlendWeights(int screen, int first, int second);
extern void Ov000_FadeIn(int white, int frames);    /* from black or white, both screens */
extern void Ov000_FadeOut(int white, int frames);
extern int Ov000_IsFadeOver(void);
extern void Ov000_UpdateScreens(void);

#include "game/types.h"
#include <nitro/vec.h>
#include "game/scene2d.h"

typedef struct {
    Vec3 position, target, up;
    char unk24[0x30];
} CameraView;                       /* 0x54 bytes */

typedef struct Ov000Button {
    u32 active : 1;                 /* takes input */
    u32 shown : 1;
    u32 chosen : 1;                 /* the pen was lifted from it */
    u32 state : 4;
    u32 x : 9, y : 9, : 7;
    u8 width, height;
    u8 animation;
    u8 frame;                       /* 0xff: the animation runs */
    u32 id : 8, unk9 : 8;
    u32 held : 1;
    u32 released : 1;
    u32 cleared : 1;
    u32 : 13;
    int unk0c;
    int (*draw)(struct Ov000Button *button);
} Ov000Button;                      /* 0x14 bytes */
extern void Ov000_DrawButton(Ov000Button *button);

#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)

extern u32 func_ov000_021b6458(Ov000Button *button);
extern void func_ov000_021b6664(Ov000Button *button, int (*draw)(Ov000Button *button));
extern void func_ov000_021b6678(Ov000Button *button, u32 x, u32 y, int width, int height);

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Ov000MenuRect;

typedef struct {
    char pad0[8];
    CellAnimation *unk8[2];
    char pad10[8];
    unsigned int unk18_0 : 4;
    unsigned int unk18_4 : 8;
    unsigned int unk18_12 : 1;
    unsigned int unk18_13 : 4;
    unsigned int unk18_17 : 4;
    unsigned int unk18_21 : 4;
    unsigned int unk18_25 : 4;
    unsigned int unk18_29 : 3;
    unsigned int unk1c_0 : 1;
    u32 unk20;
    int unk24;
    int unk28;
    Ov000MenuRect unk2c;
    Ov000MenuRect unk34[8];
    TextState unk74;
    const char *unka8;
} Ov000Menu;
extern void func_ov000_021b6db0(Ov000Menu *obj, Ov000MenuRect rect, int step);
extern void func_ov000_021b7268(Ov000Menu *obj);
extern int func_ov000_021b7684(Ov000Menu *obj, int x, int y, Ov000MenuRect *cur);
extern void func_ov000_021b7754(Ov000Menu *obj);
extern int func_ov000_021b77b8(Ov000Menu *obj);
extern int func_ov000_021b6420(Ov000Button *button);
extern void func_ov000_021b643c(Ov000Button *button);
extern void func_ov000_021b666c(Ov000Button *button, int animation, int frame);
extern void func_ov000_021b64ac(Ov000Button *button);

#ifndef REG_MTX_PUSH
#define REG_MTX_PUSH (*(volatile u32 *)0x04000444)
#define REG_MTX_POP (*(volatile u32 *)0x04000448)
#define REG_MTX_SCALE (*(volatile u32 *)0x0400046c)
#define REG_MTX_TRANS (*(volatile u32 *)0x04000470)
#define REG_TEXCOORD (*(volatile u32 *)0x04000488)
#define REG_VTX_16 (*(volatile u32 *)0x0400048c)
#define REG_POLYGON_ATTR (*(volatile u32 *)0x040004a4)
#define REG_TEXIMAGE_PARAM (*(volatile u32 *)0x040004a8)
#define REG_PLTT_BASE (*(volatile u32 *)0x040004ac)
#define REG_DIF_AMB (*(volatile u32 *)0x040004c0)
#define REG_SPE_EMI (*(volatile u32 *)0x040004c4)
#define REG_BEGIN_VTXS (*(volatile u32 *)0x04000500)
#define REG_END_VTXS (*(volatile u32 *)0x04000504)
#endif

#ifndef VRAM_LCDC
#define VRAM_LCDC ((void *)0x06800000)
#endif

#ifndef MAIN_OAM
#define MAIN_OAM ((void *)0x07000000)
#endif

#ifndef REG_DB_BG3PA
#define REG_DB_BG3PA ((void *)0x04001030)
#endif

#ifndef DB_OBJ_PALETTE
#define DB_OBJ_PALETTE(n) ((u16 *)(0x05000600 + (n) * PALETTE_SIZE))
#endif

#endif /* GAME_OV000_CORE_H_ */
