#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/ov021_shared.h"
#include "../game/shared_scene.h"
#include <nnsys/fnd_heap.h>

extern Ov021_02262028 data_ov021_02279474;
extern const char data_ov021_02279194[];
extern const char data_ov021_022791a8[];
extern void *data_020956d0;
extern TextState data_02092530;

extern void func_ov021_02278f5c(Ov021_02262028 *arg0, const char *name, int arg2, int arg3, int arg4);
extern void func_02007488(void *block, int group);
extern void func_ov021_0227893c(char *src, int offset);
extern void func_02007244(void *block);
extern void *func_02006cbc(const char *name, int align);

void func_ov021_02278194(void) {
    char *string;
    char *tiles;
    void *file;
    void **heap;

    func_ov021_02278f5c(&data_ov021_02279474, data_ov021_02279194, 1, 0, 0);
    string = GameText_Get(0xc9);
    if (gSharedState.duelType == 1) {
        string = GameText_Get(gSharedState.gameNumber + 0xca);
    }
    heap = &data_020956d0;
    tiles = NNS_FndAllocFromExpHeapEx(*heap, 0x400, 4);
    if (tiles) {
        func_02007488(tiles, 0);
    }
    MI_CpuClearFast(tiles, 0x400);
    Text_Draw(&data_02092530, string, tiles, 0, 2, 0xc);
    func_ov021_0227893c(tiles, 0x16000);
    data_ov021_022792e0.unk8c = data_02092530.x;
    func_02007244((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(*heap, tiles);

    file = func_02006cbc(data_ov021_022791a8, 4);
    {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.layer = 4;
        load.file = file;
        load.tileOffset = -1;
        load.paletteOffset = 0x20;
        GraphicsLoad_Run(&load);
    }
    func_02006c94(file);
}
