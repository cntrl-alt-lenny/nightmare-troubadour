#include "game/memory_clear.h"

typedef unsigned char u8;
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

static inline void *GetSubObjTiles(void) {
    return (void *)0x6600000;
}

void func_ov000_021c693c(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;

    if (data_02096fa8.unk4_0 == 0) {
        char *tiles;
        int i;
        int column;

        if (state->unk60 != 0) {
            int found = 0;
            int j;
            for (j = state->unk60; j < state->unk68; j++) {
                if (state->unkc8[j * 2] != 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                state->unk60--;
            }
        }
        state->unkc8[state->unk60 * 2] = 0;
        state->unkc8[state->unk60 * 2 + 1] = 0;
        for (i = state->unk60; i < state->unk68; i++) {
            state->unkc8[i * 2] = state->unkc8[(i + 1) * 2];
            state->unkc8[i * 2 + 1] = state->unkc8[(i + 1) * 2 + 1];
        }
        tiles = GetSubObjTiles();
        for (column = 0; column < state->unk68; column++) {
            MI_CpuClearFast(tiles + column * 0x80, 0x80);
            if (state->unkc8[column * 2] != 0) {
                u8 *p = (u8 *)state->unkc8;
                Text_DrawGlyph(&data_02093df0, (p[column * 2] << 8) + (p + column * 2)[1],
                    tiles + column * 0x80, 2, 2, 12);
            }
        }
    } else {
        char *tiles;
        int i;
        int column;

        if (state->unk60 != 0) {
            int found = 0;
            int j;
            for (j = state->unk60; j < state->unk68; j++) {
                if (state->unkc8[j] != 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                state->unk60--;
            }
        }
        state->unkc8[state->unk60] = 0;
        state->unk70[state->unk60] = 0;
        for (i = state->unk60; i < state->unk68; i++) {
            state->unkc8[i] = state->unkc8[i + 1];
            state->unk70[i] = state->unk70[i + 1];
        }
        tiles = GetSubObjTiles();
        for (column = 0; column < state->unk68; column++) {
            MI_CpuClearFast(tiles + column * 0x80, 0x80);
            if (state->unkc8[column] != 0) {
                Text_DrawGlyph(&data_02093df0, (u8)state->unkc8[column],
                    tiles + column * 0x80, 2, 2, 12);
            }
        }
    }
}
