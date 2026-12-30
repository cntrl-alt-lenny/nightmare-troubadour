#include "game/angle_tables.h"
#include "game/scene2d.h"
#include "game/sprite_cell.h"
#include "game/main_shared.h"
#include "game/ov018_shared.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct SoundEntry;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    u8 x;
    u8 y;
    u8 width;
    u8 unk3;
} Window;

extern Window data_ov000_021c7c08;

extern void func_ov000_021b7ce8(int screen, int first, int second);
extern void Ov000_SetBlendWeights(int screen, int first, int second);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
extern unsigned int Touch_IsHeld(void);
extern void Touch_GetPoint(int *x, int *y);
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);
extern u32 func_02006590(void);

void func_ov018_0225f6b0(void)
{
    Ov018_022602c0 *state = &data_ov018_022602c0;

    switch (state->unk2d0) {
    case 0:
        break;
    case 1:
        func_ov000_021b7ce8(0, 8, 0x33);
        Ov000_SetBlendWeights(0, 0, 0x10);
        Ov000_ShowPlanes(0, 8);
        state->unk2d0++;
        state->unk2d8 = 0;
        return;
    case 2: {
        int level;
        int fade = state->unk2d8;
        int offset = -(gSinCosTable[((fade << 6) >> 4) * 2] << 5) >> 12;
        u32 scroll;

        fade += 0x18;
        if (fade > 0xff) {
            fade = 0xff;
            Ov000_ShowPlanes(0, 4);
            state->unk2d0++;
        }
        level = fade * 13 / 255;
        Ov000_SetBlendWeights(0, level, 0x10 - level);
        scroll = ((u32)offset << 16) & 0x1ff0000;
        REG_BG2OFS = scroll;
        REG_BG3OFS = scroll;
        state->unk2d8 = (u8)fade;
        return;
    }
    case 3: {
        Window *window = &data_ov000_021c7c08;
        int choice = state->unk2d4;
        int touched = 0;
        int i;
        int spriteX;

        if (Touch_IsHeld()) {
            int px, py;
            int x = window->x * 8 - 0x12;
            int y = window->y * 8 + 0x20;
            int width = window->width * 8 + 0x12;

            Touch_GetPoint(&px, &py);
            if (px > x && px < x + width && py > y && py < y + 0x20) {
                choice = (py - y) / 16;
                touched = 1;
            }
        } else if (data_02094c60.unk44 & 0x40) {
            if (choice-- == 0) {
                choice = 1;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk44 & 0x80) {
            if (++choice == 2) {
                choice = 0;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }

        spriteX = window->x * 8 - 10;
        for (i = 0; i < 2; i++) {
            CellAnimation *sprite = state->unkd0;
            int pos[2];

            G2d_ApplyCellFrame(sprite, (u16)(i == choice ? touched + 1 : 0));
            pos[0] = spriteX << 12;
            pos[1] = (window->y * 8 + 0x22 + i * 16) << 12;
            func_0201c010(1, sprite->currentCell, pos, 0, 0, 0, 0, 0, 0x8000, 0x400, 0, 0);
        }

        if (data_02094c60.unk44 & 1) {
            Ov000_HidePlanes(0, 4);
            Sound_PlayEffect(0x3a, -1, 0, 1);
            state->unk2d0++;
        } else if (data_02094c60.unk44 & 2) {
            Ov000_HidePlanes(0, 4);
            Sound_PlayEffect(0x46, -1, 0, 1);
            choice = 1;
            state->unk2d0++;
        } else if (func_02006590()) {
            int px, py;
            int x = window->x * 8;
            int y = window->y * 8 + 0x20;
            int width = window->width * 8;

            Touch_GetPoint(&px, &py);
            if (px > x && px < x + width && py > y && py < y + 0x20) {
                Ov000_HidePlanes(0, 4);
                Sound_PlayEffect(0x3a, -1, 0, 1);
                state->unk2d0++;
            }
        }
        state->unk2d4 = (u8)choice;
        return;
    }
    case 4: {
        int level;
        int fade = state->unk2d8;
        int offset = -(gSinCosTable[((fade << 6) >> 4) * 2] << 5) >> 12;
        u32 scroll;

        fade -= 0x18;
        if (fade < 0) {
            fade = 0;
            Ov000_HidePlanes(0, 8);
            state->unk2d0++;
        } else {
            level = fade * 13 / 255;
            Ov000_SetBlendWeights(0, level, 0x10 - level);
        }
        scroll = ((u32)offset << 16) & 0x1ff0000;
        REG_BG2OFS = scroll;
        REG_BG3OFS = scroll;
        state->unk2d8 = (u8)fade;
        break;
    }
    }
}
