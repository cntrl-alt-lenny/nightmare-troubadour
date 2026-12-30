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

extern GraphicsMapArea data_ov018_02274ea0;
extern const char data_ov018_022750a0[];
extern const char data_ov018_022750bc[];
extern TextState data_020924d0;

extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void *func_02006c8c(const char *name, int align);
extern void func_02007214(void *block);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);

void func_ov018_0227497c(char *heading)
{
    GraphicsLoadRequest load;
    char string[0x40];
    GraphicsMapArea pair = data_ov018_02274ea0;
    GraphicsFile *file;
    char *tiles;
    u16 *map;

    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x61c;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x410;
    MI_CpuClearFast(Layer_GetMap(3), 0x800);
    MI_CpuClearFast(Layer_GetMap(3), 0x800);

    func_0201b900(&load);
    load.file = func_02006c8c(data_ov018_022750a0, 4);
    load.layer = 3;
    load.area.x = pair.x;
    load.area.y = pair.y;
    load.useArea = 1;
    load.map = 0;
    load.tileOffset = 0x20;
    load.paletteOffset = 0x100;
    GraphicsLoad_Run(&load);
    file = load.file;
    func_02007214((Ov000TextureNode *)file);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, file);

    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    MI_CpuClearFast(Layer_GetTiles(2), 0x4000);

    tiles = (char *)Layer_GetTiles(2) + 0x20;
    map = Layer_GetMap(2) + (data_ov000_021c57ac[0].heading.x + data_ov000_021c57ac[0].heading.y * 32);
    Text_InitArea(&data_020924d0, 25, 4);
    Text_SetSpacing(&data_020924d0, 0, 14);
    Text_DrawWithOutline(&data_020924d0, heading, tiles, 1, 1, 12);
    Text_WriteMap(&data_020924d0, map, 1, 0);

    tiles = (char *)Layer_GetTiles(2) + 0xca0;
    map = Layer_GetMap(2) + (data_ov000_021c57ac[0].window.x + data_ov000_021c57ac[0].window.y * 32);
    Text_InitArea(&data_020924d0, 13, 8);
    Text_SetSpacing(&data_020924d0, 0, 16);
    strcpy(string, GameText_Get(0x165));
    strcat(string, data_ov018_022750bc);
    strcat(string, GameText_Get(0x166));
    Text_DrawWithOutline(&data_020924d0, string, tiles, 1, 1, 12);
    Text_WriteMap(&data_020924d0, map, 0x65, 0);

    data_ov018_022750c0.unk2d0 = 1;
    data_ov018_022750c0.unk2d4 = 0;
    data_ov018_022750c0.unk2d8 = 0;
}
