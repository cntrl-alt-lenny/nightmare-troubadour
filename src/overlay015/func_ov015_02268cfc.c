#include "game/ov015_shared.h"
#include "game/scene2d.h"

#define REG_BG1OFS (*(volatile u32 *)0x04000014)

typedef struct {
    u8 x;
    u8 y;
} BytePair;

typedef struct {
    BytePair unk0[3];
} BytePairs;

extern BytePairs data_ov015_0226a108;
extern BytePairs data_ov015_0226a100;
extern TextState data_ov015_0226c550[];
extern Ov015_0226ba90 data_ov015_0226ba90;

void func_ov015_02268cfc(void) {
    Ov015_0226ba90 *work = &data_ov015_0226ba90;
    int offset = 0x20;
    TextState *area = data_ov015_0226c550;
    BytePairs sizes = data_ov015_0226a108;
    BytePairs positions = data_ov015_0226a100;
    u32 i;
    int width;
    int height;
    TextState *text;

    for (i = 0; i < 3; area++, i++) {
        Vram_GetSubBg0TileBase();
        height = sizes.unk0[i].y;
        width = sizes.unk0[i].x;
        Text_InitArea(area, width, height);
        Text_WriteMap(area, G2S_GetBG0ScrPtr() + (positions.unk0[i].x + positions.unk0[i].y * 32),
                      offset / 32, 13);
        offset += width * 32 * height;
    }

    text = &work->unkb5c;
    G2_GetBG1CharPtr();
    Text_InitArea(text, 11, 20);
    Text_WriteMap(text, (u16 *)G2_GetBG1ScrPtr() + 0xf1, 1, 14);

    text = &work->unkb90;
    G2_GetBG1CharPtr();
    Text_InitArea(text, 12, 20);
    Text_SetSpacing(text, 0, 12);
    Text_WriteMap(text, (u16 *)G2_GetBG1ScrPtr() + 0xe5, 0xdd, 15);

    REG_BG1OFS = 0x1fe0000;
}
