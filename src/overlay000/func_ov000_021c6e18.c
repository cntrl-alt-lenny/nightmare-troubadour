#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct {
    char pad0[0x60];
    int unk60;
    char pad64[4];
    int unk68;
    int unk6c;
    int unk70[22];
    char unkc8[22];
} Struct_ov000_0225dcc4;

extern Struct_02096fa8 data_02096fa8;
extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern TextState data_02093df0;
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);

extern u16 data_02060934[];
extern void Text_InitArea(TextState *text, int width, int height);
extern void GXS_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern int func_02000d5c(const char *string, int size);

static inline void *GetSubObjTiles(void) {
    return (void *)0x6600000;
}

void func_ov000_021c6e18(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    char *tiles;
    u16 palette[16];

    Text_InitArea(&data_02093df0, 2, 2);
    GXS_LoadOBJPltt(data_02060934, 0, 0x20);
    Palette_MakeGradient(palette, 0, 0x7fff);
    MIi_CpuCopyFast(palette, (void *)0x5000620, 0x20);
    Palette_MakeGradient(palette, 0x3c00, 0x7fff);
    MIi_CpuCopyFast(palette, (void *)0x5000640, 0x20);

    tiles = GetSubObjTiles();
    if (data_02096fa8.unk4_0 == 0) {
        int column;

        for (column = 0; column < state->unk68; column++) {
            MI_CpuClearFast(tiles + column * 0x80, 0x80);
            if (state->unkc8[column * 2] != 0) {
                u8 *p = (u8 *)state->unkc8;
                Text_DrawGlyph(&data_02093df0, (p[column * 2] << 8) + (p + column * 2)[1],
                    tiles + column * 0x80, 2, 2, 12);
            }
        }
    } else {
        int column;

        for (column = 0; column < state->unk68; column++) {
            MI_CpuClearFast(tiles + column * 0x80, 0x80);
            if (state->unkc8[column] != 0) {
                int code = (u8)state->unkc8[column];
                Text_DrawGlyph(&data_02093df0, code,
                    tiles + column * 0x80, 2, 2, 12);
                state->unk70[column] = func_02000d5c((char *)&code, 12);
            }
        }
    }
}
