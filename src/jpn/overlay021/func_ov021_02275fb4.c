#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/ov021_shared.h"
#include "../game/shared_scene.h"
#include <nnsys/fnd_heap.h>

extern Ov021_02262028 data_ov021_02277294;
extern const char data_ov021_02276fb4[];
extern const char data_ov021_02276fc8[];
extern void *data_02095670;
extern TextState data_020924d0;

extern void func_ov021_02276d7c(Ov021_02262028 *arg0, const char *name, int arg2, int arg3, int arg4);
extern void func_02007458(void *block, int group);
extern void func_ov021_0227675c(char *src, int offset);
extern void func_02007214(void *block);
extern void *func_02006c8c(const char *name, int align);

void func_ov021_02275fb4(void) {
    char *string;
    char *tiles;
    void *file;
    void **heap;

    func_ov021_02276d7c(&data_ov021_02277294, data_ov021_02276fb4, 1, 0, 0);
    string = GameText_Get(0xc9);
    if (gSharedState.duelType == 1) {
        string = GameText_Get(gSharedState.gameNumber + 0xca);
    }
    heap = &data_02095670;
    tiles = NNS_FndAllocFromExpHeapEx(*heap, 0x400, 4);
    if (tiles) {
        func_02007458(tiles, 0);
    }
    MI_CpuClearFast(tiles, 0x400);
    Text_Draw(&data_020924d0, string, tiles, 0, 2, 0xc);
    func_ov021_0227675c(tiles, 0x16000);
    data_ov021_02277100.unk8c = data_020924d0.x;
    func_02007214((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(*heap, tiles);

    file = func_02006c8c(data_ov021_02276fc8, 4);
    {
        GraphicsLoadRequest load;

        func_0201b900(&load);
        load.layer = 4;
        load.file = file;
        load.tileOffset = -1;
        load.paletteOffset = 0x20;
        GraphicsLoad_Run(&load);
    }
    func_02006c64(file);
}
