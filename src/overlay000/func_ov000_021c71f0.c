#include "game/memory_clear.h"
#include "game/ov000_curve.h"
#include "game/types.h"

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

typedef struct TextState TextState;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[0x18];
    int unk5c;
    int unk60;
    int unk64;
    char pad68[0x76];
    char unkDe[2];
    char padE0[0x340];
    Ov000Curve unk420;
} Struct_ov000_0225dcc4;

typedef struct {
    u8 high;
    u8 low;
} WideChar;

extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern Struct_02096fa8 gSave;
extern TextState data_02093df0;

extern char *func_ov000_021c7438(int page);
extern int Runtime_GetStringLength(const unsigned char *s);
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);
extern int func_02000d5c(const char *string, int size);
extern void func_ov000_021b6ccc(Ov000Curve *bar, int x, int y, int width, int height, int arrowHeight, int thumbHeight, int total, int page);

static inline void *GetSubObjTiles(void) {
    return (void *)0x6600000;
}

void func_ov000_021c71f0(int page) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    const u8 *text;
    char *vram;
    int length;
    int row;
    int col;

    state->unk5c = page;
    state->unk64 = 0;
    text = (const u8 *)func_ov000_021c7438(page);
    vram = GetSubObjTiles();
    MI_CpuClearFast(vram + 0xa00, 0x2680);
    if (gSave.unk4_0 == 0) {
        length = (u32)Runtime_GetStringLength(text) / 2;
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 11; col++) {
                int index = col + row * 11;

                Text_DrawGlyph(&data_02093df0, (((const WideChar *)text)[index].high << 8) + ((const WideChar *)text)[index].low,
                    vram + (index + 0x14) * 0x80, 2, 2, 12);
            }
        }
    } else {
        int row;
        int col;
        int index;

        length = Runtime_GetStringLength(text);
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 11; col++) {
                index = col + row * 11;
                if (index < length) {
                    int code = text[index];
                    int x = (16 - func_02000d5c((const char *)&code, 12)) / 2;

                    Text_DrawGlyph(&data_02093df0, text[index],
                        vram + (index + 0x14) * 0x80, x, 2, 12);
                }
            }
        }
    }
    func_ov000_021b6ccc(&state->unk420, 0xe2, 0x27, 0x11, 0x71, 0xd, 0x17, (length + 10) / 11, 7);
    if (page == 3) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~2) << 8);
    }
}
