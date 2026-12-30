#include "game/angle_tables.h"
#include "game/ov000_core.h"
#include "game/scene2d.h"
#include "game/sprite_cell.h"
#include "game/main_shared.h"
#include "game/ov018_shared.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct SoundEntry;

typedef struct {
    int x;
    int y;
} Vec2;

extern const u16 data_ov018_02260070[][2];
extern const u16 data_ov018_02260072[][2];

extern void func_ov018_0225fe38(void);
extern int Ov000_IsFadeOver(void);
extern void Ov000_FadeOut(int white, int frames);
extern void func_ov018_0225ffa0(void);
extern void func_ov018_0225feb4(u32 id);
extern int func_ov018_0225e8cc(void);
extern void Ov000_DrawButton(Ov000Button *button);
extern void func_ov018_0225ea20(int index, int fast);
extern char *GameText_Get(int id);
extern void func_ov018_0225fb6c(char *text);
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);
extern void func_ov018_0225f6b0(void);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern void SpriteList_Send(int);
extern void SpriteList_Clear(int);
extern void Ov000_UpdateScreens(void);

static inline void DrawCell(CellAnimation *sprite, int x, int y, int frame)
{
    int pos[2];

    pos[0] = x << 12;
    pos[1] = y << 12;
    G2d_ApplyCellFrame(sprite, frame);
    func_0201c010(1, sprite->currentCell, pos, 0, 0, 0, 0x11, 2, 0, 0, 0, 0);
}

int func_ov018_0225e3ac(void)
{
    Ov018_022602c0 *work = &data_ov018_022602c0;
    int state;
    s32 *timer;
    u32 index;
    int j;
    int i;
    int slot;
    Ov000Button *button;

    func_ov018_0225fe38();
    state = work->unk2c4_25;
    switch (state) {
    case 0:
        if (Ov000_IsFadeOver()) {
            state++;
        }
        break;
    case 3:
        if (Ov000_IsFadeOver()) {
            return 1;
        }
        break;
    case 2:
        if (work->unk2d0 == 5) {
            work->unk2d0 = 0;
            if (work->unk2d4 == 0) {
                state = 3;
                Ov000_FadeOut(0, 0x10);
            } else {
                state = 1;
                func_ov018_0225ffa0();
                func_ov018_0225feb4(4);
            }
        }
        break;
    default:
        func_ov018_0225e8cc();
        break;
    }
    work->unk2c4_25 = (u8)state;

    for (i = 0; i < 5; i++) {
        if (work->unk2c4_25 == 1) {
            func_ov000_021b64ac(&work->unk12c[i]);
        }
        Ov000_DrawButton(&work->unk12c[i]);
    }

    timer = &work->unk2bc;
    if (*timer != 0) {
        work->unk2c0 = work->unk2c4_0 + ((work->unk2c4_11 * gSinCosTable[((0x100000 - *timer) >> 10) * 2]) >> 12);
        *timer -= 0x2a000;
        if (*timer < 0) {
            *timer = 0;
        }
        if (*timer <= 0x1000) {
            func_ov018_0225ea20(work->unk2c4_21, 1);
            work->unk2c4_9++;
        }
    }
    REG_DB_BG0OFS = work->unk2c0 & 0x1ff;

    button = work->unk12c;
    for (slot = 0; slot < 4; button++, slot++) {
        if (func_ov000_021b6458(button) && (slot != 4 || work->unk2c4_21 != 4)) {
            func_ov018_0225ea20(slot, 1);
            work->unk2c4_9 = 0;
            func_ov018_0225feb4(slot + 2);
            if (work->unk2c4_21 == slot) {
                if (work->unk2c4_21 == 2) {
                    work->unk2c4_25 = 2;
                    func_ov018_0225fb6c(GameText_Get(0x10b));
                } else {
                    work->unk2c4_25 = 3;
                    Ov000_FadeOut(0, 0x10);
                }
                if (work->unk2c4_21 == 3) {
                    Sound_PlayEffect(0x42, -1, 0, 1);
                } else {
                    Sound_PlayEffect(0x3a, -1, 0, 1);
                }
            } else {
                work->unk2c4_21 = slot;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
        }
    }

    index = work->unk2c4_21;
    if (index < 3) {
        CellAnimation *sprite = work->unkc0;
        int y = func_ov000_021b6420(&work->unk12c[index]);

        DrawCell(sprite, data_ov018_02260070[index][0] - 3, y + (data_ov018_02260072[index][0] - 3), 3);
    }
    func_ov000_021b7268(&work->unk190);
    func_ov018_0225f6b0();
    NNS_G2dTickCellAnimation(work->unkc0, 0x1000);
    NNS_G2dTickCellAnimation(work->unkc8, 0x1000);
    NNS_G2dTickCellAnimation(work->unkcc, 0x1000);

    if (work->unk2c4_25 == 1 && work->unk2c4_21 != 4 && (func_ov000_021b6458(&work->unk12c[4]) || (data_02094c60.unk44 & 1))) {
        if (work->unk2c4_21 == 2) {
            work->unk2c4_25 = 2;
            func_ov018_0225fb6c(GameText_Get(0x10b));
        } else {
            work->unk2c4_25 = 3;
            Ov000_FadeOut(0, 0x10);
        }
        if (work->unk2c4_21 == 3) {
            Sound_PlayEffect(0x42, -1, 0, 1);
        } else {
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
    }

    for (j = 0; j < 5; j++) {
        func_ov000_021b643c(&work->unk12c[j]);
    }
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    Ov000_UpdateScreens();
    return 0;
}
