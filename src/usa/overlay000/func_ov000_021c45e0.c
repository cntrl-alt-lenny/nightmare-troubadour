#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/save.h"
#include "../game/scene2d.h"

extern TextState data_02092530;
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);

static inline void *GetSubObjTiles(void) {
    return (void *)SUB_OBJ_TILES;
}

void func_ov000_021c45e0(void) {
    Ov000_0225dcc4 *state = &data_ov000_02274ce4;

    if (gSave.language == 0) {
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
                Text_DrawGlyph(&data_02092530, (p[column * 2] << 8) + (p + column * 2)[1],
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
                Text_DrawGlyph(&data_02092530, (u8)state->unkc8[column],
                    tiles + column * 0x80, 2, 2, 12);
            }
        }
    }
}
