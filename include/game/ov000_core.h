/* game/ov000_core.h: overlay 0, the story base: event scripts, portraits, menus. The scenes that
 * run on top of it (the player's room, Duel Academy, the map) call these functions. */
#ifndef GAME_OV000_CORE_H_
#define GAME_OV000_CORE_H_

#include "game/types.h"

#define PLANES_AND_BACKDROP 63
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
/* The brightness of some planes, -16 (black) to 16 (white). With all planes it is that of the whole
 * screen, and the blending below goes on. */
extern void Ov000_AddBrightPlanes(int screen, int planes);
extern void Ov000_SetBrightness(int screen, int brightness);
/* Blends the planes `first` with those of `second` that are behind them; weights are 0 to 16. */
extern void Ov000_FadeIn(int white, int frames);    /* from black or white, both screens */
extern void Ov000_FadeOut(int white, int frames);
extern int Ov000_IsFadeOver(void);
extern void Ov000_UpdateScreens(void);

typedef struct Ov000Button {
    u32 : 1;
    u32 shown : 1;
    u32 : 1;
    u32 : 4;
    u32 : 9, : 9, : 7;
    u32 : 8, : 8;
    u32 : 8;
    s32 : 8;
    u32 : 8, : 8;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    u32 : 13;
    int unk0c;
    int (*draw)(struct Ov000Button *button);
} Ov000Button;                      /* 0x14 bytes */
extern void Ov000_DrawButton(Ov000Button *button);

#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)

#endif /* GAME_OV000_CORE_H_ */
