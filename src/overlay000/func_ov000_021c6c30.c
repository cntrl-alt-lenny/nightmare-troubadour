#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
    char pad8[0x5c4];
    u8 unk5cc_0 : 3;
    u8 unk5cc_3 : 3;
    u8 unk5cc_6 : 2;
} Struct_02096fa8;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[0x10];
    int unk54;
    char pad58[4];
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70[22];
    char unkc8[];
} Struct_ov000_0225dcc4;

extern Struct_02096fa8 data_02096fa8;
extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern TextState data_02093df0;
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);
extern const u8 data_ov000_0225a58c[];
extern int func_02000d5c(const char *string, int size);

int func_ov000_021c6c30(int code) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;

    if (data_02096fa8.unk4_0 == 0) {
        int index;
        const u8 *p;

        if (code == (data_ov000_0225a58c[0] << 8) + data_ov000_0225a58c[1]) {
            code = 0;
        }
        state->unkc8[state->unk60 * 2] = (u16)code >> 8;
        state->unkc8[state->unk60 * 2 + 1] = code;
        index = state->unk60;
        MI_CpuClearFast((char *)0x6600000 + index * 0x80, 0x80);
        p = (const u8 *)state->unkc8 + index * 2;
        Text_DrawGlyph(&data_02093df0, (p[0] << 8) + p[1],
            (char *)0x6600000 + index * 0x80, 2, 2, 12);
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
        if (func_02000d5c(state->unkc8, 12) > state->unk6c) {
            state->unkc8[state->unk60] = old;
            return 0;
        }
        state->unk70[state->unk60] = func_02000d5c((char *)&code, 12);
        index = state->unk60;
        MI_CpuClearFast((char *)0x6600000 + index * 0x80, 0x80);
        Text_DrawGlyph(&data_02093df0, (u8)state->unkc8[index],
            (char *)0x6600000 + index * 0x80, 2, 2, 12);
        if (state->unk60 < state->unk68 - 1) {
            state->unk60++;
        } else {
            state->unk54 = 0x37;
        }
    }
    return 1;
}
