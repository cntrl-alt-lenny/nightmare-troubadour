#include "../game/ov000_shared.h"
#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/text.h"
#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov018_shared.h"
#include "../game/scene2d.h"

typedef struct GraphicsFile GraphicsFile;

extern GraphicsMapArea data_ov018_02277080;
extern const char data_ov018_02277280[];
extern const char data_ov018_0227729c[];
extern TextState data_02092530;

extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void *func_02006cbc(const char *name, int align);
extern void func_02007244(void *block);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);

void func_ov018_02276b5c(char *heading)
{
    GraphicsLoadRequest load;
    char string[0x40];
    GraphicsMapArea pair = data_ov018_02277080;
    GraphicsFile *file;
    char *tiles;
    u16 *map;

    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x61c;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x410;
    MI_CpuClearFast(Layer_GetMap(3), 0x800);
    MI_CpuClearFast(Layer_GetMap(3), 0x800);

    func_0201b948(&load);
    load.file = func_02006cbc(data_ov018_02277280, 4);
    load.layer = 3;
    load.area.x = pair.x;
    load.area.y = pair.y;
    load.useArea = 1;
    load.map = 0;
    load.tileOffset = 0x20;
    load.paletteOffset = 0x100;
    GraphicsLoad_Run(&load);
    file = load.file;
    func_02007244((Ov000TextureNode *)file);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);

    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    MI_CpuClearFast(Layer_GetTiles(2), 0x4000);

    tiles = (char *)Layer_GetTiles(2) + 0x20;
    map = Layer_GetMap(2) + (data_ov000_021c58a8[0].heading.x + data_ov000_021c58a8[0].heading.y * 32);
    Text_InitArea(&data_02092530, 25, 4);
    Text_SetSpacing(&data_02092530, 0, 14);
    Text_DrawWithOutline(&data_02092530, heading, tiles, 1, 1, 12);
    Text_WriteMap(&data_02092530, map, 1, 0);

    tiles = (char *)Layer_GetTiles(2) + 0xca0;
    map = Layer_GetMap(2) + (data_ov000_021c58a8[0].window.x + data_ov000_021c58a8[0].window.y * 32);
    Text_InitArea(&data_02092530, 13, 8);
    Text_SetSpacing(&data_02092530, 0, 16);
    strcpy(string, GameText_Get(0x165));
    strcat(string, data_ov018_0227729c);
    strcat(string, GameText_Get(0x166));
    Text_DrawWithOutline(&data_02092530, string, tiles, 1, 1, 12);
    Text_WriteMap(&data_02092530, map, 0x65, 0);

    data_ov018_022772a0.unk2d0 = 1;
    data_ov018_022772a0.unk2d4 = 0;
    data_ov018_022772a0.unk2d8 = 0;
}
