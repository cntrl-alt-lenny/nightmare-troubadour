#include <nitro/mi.h>
#include "../game/ov000_curve.h"
#include "../game/save.h"
#include "game/types.h"
#include "../game/ov000_shared.h"
#include "../game/scene2d.h"

typedef struct TextState TextState;

typedef struct {
    u8 high;
    u8 low;
} WideChar;

extern TextState data_020924d0;

extern const char *func_ov000_021c4fe0(int page);
extern int Runtime_GetStringLength(const char *s);
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);
extern int func_02000cf4(const char *string, int size);

static inline void *GetSubObjTiles(void) {
    return (void *)SUB_OBJ_TILES;
}

void func_ov000_021c4d98(int page) {
    Ov000_0225dcc4 *state = &data_ov000_02272b04;
    const u8 *text;
    char *vram;
    int length;
    int row;
    int col;

    state->unk5c = page;
    state->unk64 = 0;
    text = (const u8 *)func_ov000_021c4fe0(page);
    vram = GetSubObjTiles();
    MI_CpuClearFast(vram + 0xa00, 0x2680);
    if (gSave.language == 0) {
        length = (u32)Runtime_GetStringLength((const char *)text) / 2;
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 11; col++) {
                int index = col + row * 11;

                Text_DrawGlyph(&data_020924d0, (((const WideChar *)text)[index].high << 8) + ((const WideChar *)text)[index].low,
                    vram + (index + 0x14) * 0x80, 2, 2, 12);
            }
        }
    } else {
        int row;
        int col;
        int index;

        length = Runtime_GetStringLength((const char *)text);
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 11; col++) {
                index = col + row * 11;
                if (index < length) {
                    int code = text[index];
                    int x = (16 - func_02000cf4((const char *)&code, 12)) / 2;

                    Text_DrawGlyph(&data_020924d0, text[index],
                        vram + (index + 0x14) * 0x80, x, 2, 12);
                }
            }
        }
    }
    func_ov000_021b4b2c(&state->unk420, 0xe2, 0x27, 0x11, 0x71, 0xd, 0x17, (length + 10) / 11, 7);
    if (page == 3) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~2) << 8);
    }
}
