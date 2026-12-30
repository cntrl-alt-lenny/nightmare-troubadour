typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x34];
} TextState;

typedef void (*TextDraw)(TextState *text, char *string, char *tiles, int x, int y, int size);

typedef struct {
    char pad0[0x74];
    TextState unk74;
    char padA8[0x70];
    char *unk118;
    char pad11c[8];
    int unk124;
    int unk128;
    u32 unk12c_0 : 10;
    u32 phase : 8;
    u32 unk12c_18 : 2;
    u32 waitsForKey : 1;
    u32 choice : 4;
    u32 unk12c_25 : 7;
} Story;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

extern Story data_ov000_0225cf5c;
extern Struct_02096fa8 data_02096fa8;

extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern void func_02005a54(TextState *text, int delay);
extern void func_ov000_021c0edc(void);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_StartTyping(TextState *text, char *string, char *tiles, int x, int y, int size, TextDraw draw);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_ov000_021c0c8c(char *string, int waits) {
    int tiles;
    Story *story = &data_ov000_0225cf5c;
    int memory;
    TextState *text;

    if (string != 0) {
        story->unk118 = string;
        tiles = story->unk124;
        text = &story->unk74;
        if (tiles == 0) {
            tiles = 0x4a0;
        }
        memory = tiles + (int)Layer_GetTiles(8);
        Text_InitArea(text, 28, 6);
        Text_SetWidthModeForLanguage(data_02096fa8.language);
        Text_SetSpacing(text, 0, 14);
        func_02005a54(text, 0);
        func_ov000_021c0edc();
        Text_StartTyping(text, string, (char *)memory, 5, 1, 12, Text_DrawWithOutline);
        Text_WriteMap(text, Layer_GetMap(8) + 0x241, tiles >> 5, 0);
        if (waits) {
            story->waitsForKey = 1;
        } else {
            story->waitsForKey = 0;
        }
    } else {
        func_ov000_021c0edc();
    }
}
