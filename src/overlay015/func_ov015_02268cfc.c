typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_BG1OFS (*(volatile u32 *)0x04000014)

typedef struct {
    char pad0[0x34];
} TextState;

typedef struct {
    u8 x;
    u8 y;
} BytePair;

typedef struct {
    BytePair unk0[3];
} BytePairs;

typedef struct {
    char pad0[0xb5c];
    TextState unkb5c;
    TextState unkb90;
} Ov015Work;

extern BytePairs data_ov015_0226a108;
extern BytePairs data_ov015_0226a100;
extern TextState data_ov015_0226c550[];
extern Ov015Work data_ov015_0226ba90;

extern void *Vram_GetSubBg0TileBase(void);
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void *G2_GetBG1CharPtr(void);
extern void *G2_GetBG1ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);

void func_ov015_02268cfc(void) {
    Ov015Work *work = &data_ov015_0226ba90;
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
