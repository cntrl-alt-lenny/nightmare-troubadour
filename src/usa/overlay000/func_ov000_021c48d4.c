#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/save.h"

extern TextState data_02092530;
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);
extern const u8 data_ov000_02271608[];
extern int func_02000cf4(const char *string, int size);

int func_ov000_021c48d4(int code) {
    Ov000_0225dcc4 *state = &data_ov000_02274ce4;

    if (gSave.language == 0) {
        int index;
        const u8 *p;

        if (code == (data_ov000_02271608[0] << 8) + data_ov000_02271608[1]) {
            code = 0;
        }
        state->unkc8[state->unk60 * 2] = (u16)code >> 8;
        state->unkc8[state->unk60 * 2 + 1] = code;
        index = state->unk60;
        MI_CpuClearFast((char *)SUB_OBJ_TILES + index * 0x80, 0x80);
        p = (const u8 *)state->unkc8 + index * 2;
        Text_DrawGlyph(&data_02092530, (p[0] << 8) + p[1],
            (char *)SUB_OBJ_TILES + index * 0x80, 2, 2, 12);
        if (state->unk60 < state->unk68 - 1) {
            state->unk60++;
        } else {
            state->unk54 = 0x37;
        }
    } else {
        int index;
        char old;

        if (code == 0) {
            code = ' ';
        }
        old = state->unkc8[state->unk60];
        state->unkc8[state->unk60] = code;
        if (func_02000cf4(state->unkc8, 12) > state->unk6c) {
            state->unkc8[state->unk60] = old;
            return 0;
        }
        state->unk70[state->unk60] = func_02000cf4((char *)&code, 12);
        index = state->unk60;
        MI_CpuClearFast((char *)SUB_OBJ_TILES + index * 0x80, 0x80);
        Text_DrawGlyph(&data_02092530, (u8)state->unkc8[index],
            (char *)SUB_OBJ_TILES + index * 0x80, 2, 2, 12);
        if (state->unk60 < state->unk68 - 1) {
            state->unk60++;
        } else {
            state->unk54 = 0x37;
        }
    }
    return 1;
}
