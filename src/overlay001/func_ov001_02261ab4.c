typedef unsigned short u16;

typedef struct {
    char pad0[0x34];
} TextState;

typedef struct {
    int unk0;
    char pad4[0xbe48];
    TextState unkbe4c;
} UnkOv001;

extern TextState data_ov001_0226ef94;
extern UnkOv001 data_ov001_022631e8;
extern void *Vram_GetSubBg1TileBase(void);
extern char *GameText_Get(int id);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_ov001_02261ab4(void) {
    char *tiles;
    TextState *text = &data_ov001_0226ef94;
    UnkOv001 *work = &data_ov001_022631e8;
    TextState *area;
    int id;

    tiles = (char *)Vram_GetSubBg1TileBase() + 0x20;
    Text_InitArea(text, 0x20, 2);
    id = work->unk0;
    if (id != 0) {
        Text_Draw(text, GameText_Get(id + 0x15e), tiles, 4, 2, 0xc);
        Text_WriteMap(text, G2S_GetBG1ScrPtr(), 1, 0);
    }
    area = &work->unkbe4c;
    Vram_GetSubBg1TileBase();
    Text_InitArea(area, 0x10, 0x14);
    Text_WriteMap(area, G2S_GetBG1ScrPtr() + 0x87, 0x41, 0xf);
}
