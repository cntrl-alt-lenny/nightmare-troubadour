typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState TextState;

typedef struct {
    char pad0[0xb0];
    int unkb0;
    int unkb4;
} Unk021be974;

extern void *G2S_GetBG2CharPtr(void);
extern void *G2S_GetBG2ScrPtr(void);
extern int Card_IsMonster(int id);
extern u32 Card_GetIcon(int id);
extern char *Card_GetName(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern TextState data_02093df0;

int func_ov005_021be974(Unk021be974 *arg0) {
    char *tiles = (char *)G2S_GetBG2CharPtr() + 0x220;
    int width;
    int row;

    if (Card_IsMonster(arg0->unkb4)) {
        width = 0x11;
    } else if (Card_GetIcon(arg0->unkb4)) {
        width = 0x17;
    } else {
        width = 0x18;
    }
    Text_InitArea(&data_02093df0, width, 3);
    Text_SetSpaceWidth(&data_02093df0, 5);
    Text_DrawWithOutline(&data_02093df0, Card_GetName(arg0->unkb4), tiles + arg0->unkb0 * 0x900, 1, 3, 12);
    Text_SetSpaceWidth(&data_02093df0, -1);
    row = arg0->unkb0;
    Text_WriteMap(&data_02093df0, (u16 *)(G2S_GetBG2ScrPtr() + (row * 3 + 4) * 64 + 8),
        row * 0x48 + 0x11, 1);
    return 1;
}
