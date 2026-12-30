#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/save.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

extern void GXS_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern TextState data_020924d0;
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);

extern u16 data_0205fc08[];
extern int func_02000cf4(const char *string, int size);

static inline void *GetSubObjTiles(void) {
    return (void *)SUB_OBJ_TILES;
}

void func_ov000_021c49c0(void) {
    Ov000_0225dcc4 *state = &data_ov000_02272b04;
    char *tiles;
    u16 palette[16];

    Text_InitArea(&data_020924d0, 2, 2);
    GXS_LoadOBJPltt(data_0205fc08, 0, 0x20);
    Palette_MakeGradient(palette, 0, 0x7fff);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(1), 0x20);
    Palette_MakeGradient(palette, 0x3c00, 0x7fff);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(2), 0x20);

    tiles = GetSubObjTiles();
    if (gSave.language == 0) {
        int column;

        for (column = 0; column < state->unk68; column++) {
            MI_CpuClearFast(tiles + column * 0x80, 0x80);
            if (state->unkc8[column * 2] != 0) {
                u8 *p = (u8 *)state->unkc8;
                Text_DrawGlyph(&data_020924d0, (p[column * 2] << 8) + (p + column * 2)[1],
                    tiles + column * 0x80, 2, 2, 12);
            }
        }
    } else {
        int column;

        for (column = 0; column < state->unk68; column++) {
            MI_CpuClearFast(tiles + column * 0x80, 0x80);
            if (state->unkc8[column] != 0) {
                int code = (u8)state->unkc8[column];
                Text_DrawGlyph(&data_020924d0, code,
                    tiles + column * 0x80, 2, 2, 12);
                state->unk70[column] = func_02000cf4((char *)&code, 12);
            }
        }
    }
}
