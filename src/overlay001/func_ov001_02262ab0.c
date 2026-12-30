#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct TextState TextState;

extern TextState data_02093df0;
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern char *GameText_Get(int id);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *strcpy(char *dst, const char *src);

typedef struct {
    u16 x, y;
} Area;

typedef struct GraphicsFile GraphicsFile;
typedef struct {
    GraphicsFile *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 12;
    u16 mapWidth : 7;
    u16 mapHeight : 7;
    u16 useArea : 1;
    u16 keepTiles : 1;
    char pad18[8];
    Area area;
} GraphicsLoadRequest;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct {
    u8 x, y, width, height;
} Window;

typedef struct {
    Window heading;
    Window window;
} Menu;

typedef struct {
    char pad0[0xe8c];
    int unke8c;
    int unke90;
    int unke94;
} UnkOv001Sub;

extern const Area data_ov001_02262d60;
extern const char data_ov001_02263198[];
extern const u8 data_ov001_022631b4[];
extern HeapInfo data_02096f64;
extern Menu data_ov000_021c7c04[];
extern UnkOv001Sub data_ov001_022661e8;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern unsigned char *strcat(unsigned char *dst, const unsigned char *src);

void func_ov001_02262ab0(char *string) {
    Area area = data_ov001_02262d60;
    GraphicsLoadRequest load;
    void *file;
    char *tiles;
    u16 *map;
    char buffer[0x44];

    MI_CpuClearFast(Layer_GetMap(8), 0x800);
    func_0201bafc(&load);
    load.file = func_02006d98(data_ov001_02263198, 4);
    load.layer = 8;
    load.area.x = area.x;
    load.area.y = area.y;
    load.useArea = 1;
    load.map = 0;
    load.tileOffset = 0x20;
    load.paletteOffset = 0x100;
    GraphicsLoad_Run(&load);
    file = load.file;
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
    MI_CpuClearFast(Layer_GetMap(7), 0x800);
    MI_CpuClearFast(Layer_GetTiles(7), 0x4000);

    tiles = (char *)Layer_GetTiles(7) + 0x20;
    map = Layer_GetMap(7) + (data_ov000_021c7c04[0].heading.x + data_ov000_021c7c04[0].heading.y * 32);
    Text_InitArea(&data_02093df0, 0x19, 4);
    Text_SetSpacing(&data_02093df0, 0, 14);
    Text_DrawWithOutline(&data_02093df0, string, tiles, 1, 1, 12);
    Text_WriteMap(&data_02093df0, map, 1, 0);

    tiles = (char *)Layer_GetTiles(7) + 0xca0;
    map = Layer_GetMap(7) + (data_ov000_021c7c04[0].window.x + data_ov000_021c7c04[0].window.y * 32);
    Text_InitArea(&data_02093df0, 13, 8);
    Text_SetSpacing(&data_02093df0, 0, 16);
    strcpy(buffer, GameText_Get(0x165));
    strcat((u8 *)buffer, data_ov001_022631b4);
    strcat((u8 *)buffer, (u8 *)GameText_Get(0x166));
    Text_DrawWithOutline(&data_02093df0, buffer, tiles, 1, 1, 12);
    Text_WriteMap(&data_02093df0, map, 0x65, 0);
    data_ov001_022661e8.unke8c = 1;
    data_ov001_022661e8.unke94 = 0;
    data_ov001_022661e8.unke90 = 0;
}
