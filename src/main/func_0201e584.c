typedef unsigned short u16;

typedef struct TextState TextState;

extern u16 data_02060934[];
extern TextState data_02093df0;

extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void *G2_GetBG1ScrPtr(void);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern int G2_GetBG1CharPtr(void);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *GameText_Get(int id);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_0201e584(void) {
    int firstTile = 0;
    char *tiles;

    GX_LoadBGPltt(data_02060934, 0x1e0, 0x20);
    Text_WriteMap(&data_02093df0, G2_GetBG1ScrPtr(), firstTile, 15);
    GXS_LoadBGPltt(data_02060934, 0x1e0, 0x20);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr(), firstTile, 15);
    tiles = (char *)G2_GetBG1CharPtr() + firstTile * 0x20;
    Text_Draw(&data_02093df0, GameText_Get(0x321), tiles, 0x16, 0x4b, 14);
    return 1;
}
