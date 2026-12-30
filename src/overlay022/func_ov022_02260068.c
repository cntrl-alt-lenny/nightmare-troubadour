#include "game/ov022_shared.h"
#include "game/shared_scene.h"
#include "game/save.h"
#include "game/memory_clear.h"

typedef struct {
    int unk0;
    int unk4;
    u8 pad8[8];
    CellAnimation *unk10;
} Unk_021c7a10;

typedef struct {
    int unk0[5][2];
} Unk_02267b68;

extern TextState data_02093df0;
extern char data_02094d22[];
extern const Unk_02267b68 data_ov022_02267b68;

extern unsigned short *G2S_GetBG2ScrPtr(void);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void *Vram_GetSubBg1TileBase(void);
extern void func_ov022_0225f3e4(Unk_021c7a10 *arg0, void *arg1, int x, int y, int arg4, int frame);

void func_ov022_02260068(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    int bottom;
    char *tiles;
    u16 *map;

    if (scene->unk70 <= 256) {
        return;
    }
    if (scene->unk58 != 0) {
        if (scene->unk78 == 0) {
            MIi_CpuCopyFast((char *)scene + 0x21a8, G2S_GetBG2ScrPtr() + 192, 64);
        }
        if (scene->unk78 < 5) {
            scene->unk78++;
            bottom = scene->unk78 * 2 + 8;
            map = G2S_GetBG2ScrPtr() + 224;
            MIi_CpuCopyFast((char *)scene + 0x2028 + (25 - bottom) * 64, map, (bottom - 7) * 64);
            if (scene->unk78 == 5) {
                tiles = (char *)Vram_GetSubBg1TileBase() + 0x26e0;
                map = G2S_GetBG1ScrPtr() + 226;
                MI_CpuClearFast(tiles, 0x12c0);
                Text_InitArea(&data_02093df0, 25, 6);
                Text_SetWidthModeForLanguage(gSharedState.nameLanguages[1]);
                if (gSave.language == 0) {
                    Text_Draw(&data_02093df0, data_02094d22, tiles, 4, 6, 12);
                    Text_SetWidthModeForLanguage(gSave.language);
                    Text_Draw(&data_02093df0, GameText_Get(0xd9), tiles, data_02093df0.x + 4, 6, 12);
                    Text_Draw(&data_02093df0, GameText_Get(0xda), tiles, 4, 18, 12);
                } else {
                    Text_Draw(&data_02093df0, data_02094d22, tiles, 4, 5, 12);
                    Text_SetWidthModeForLanguage(gSave.language);
                    Text_Draw(&data_02093df0, GameText_Get(0xd9), tiles, 4, 18, 12);
                    Text_Draw(&data_02093df0, GameText_Get(0xda), tiles, 4, 30, 12);
                }
                Text_WriteMap(&data_02093df0, map, 0x137, 0);
            }
        } else if (scene->unk94 >= 0) {
            Unk_02267b68 frames = data_ov022_02267b68;

            func_ov022_0225f3e4((Unk_021c7a10 *)&scene->unk2B40, (void *)2, 36,
                                112 - scene->unk88, 2, (scene->unk94 == 1) + (frames.unk0 + gSave.language)[-1][0]);
            func_ov022_0225f3e4((Unk_021c7a10 *)&scene->unk2B40, (void *)2, 140,
                                112 - scene->unk88, 2, (scene->unk94 == 2) + (frames.unk0 + gSave.language)[-1][1]);
        }
    } else if (scene->unk78 > 0) {
        if (scene->unk78 == 5) {
            MI_CpuClearFast(G2S_GetBG1ScrPtr() + 226, 0x180);
        }
        scene->unk78--;
        if (scene->unk78 == 0) {
            MIi_CpuCopyFast((char *)scene + 0x1768, G2S_GetBG2ScrPtr(), 0x1c0);
            MI_CpuClearFast(G2S_GetBG2ScrPtr() + 224, 0xc0);
        } else {
            bottom = scene->unk78 * 2 + 8;
            map = G2S_GetBG2ScrPtr() + 224;
            MIi_CpuCopyFast((char *)scene + 0x2028 + (25 - bottom) * 64, map, (bottom - 7) * 64);
            MI_CpuClearFast(G2S_GetBG2ScrPtr() + bottom * 32, 0x80);
        }
    }
    scene->unk88 = 0;
}
