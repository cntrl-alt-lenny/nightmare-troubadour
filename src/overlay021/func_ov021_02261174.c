#include "game/background_load.h"
#include "game/memory_clear.h"
#include "game/ov000_object.h"
#include "game/ov021_shared.h"
#include "game/shared_scene.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    void *unk10[2];
    void *unk18;
    void *unk1c;
} Unk_021c7b80;

extern Unk_021c7b80 data_ov021_02262474;
extern const char data_ov021_02262174[];
extern const char data_ov021_02262188[];
extern void *data_02096f90;
extern TextState data_02093df0;

extern void func_ov021_02261f40(Unk_021c7b80 *arg0, const char *name, int arg2, int arg3, int arg4);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void func_ov021_0226191c(char *src, int offset);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern void *func_02006d98(const char *name, int align);

void func_ov021_02261174(void) {
    char *string;
    char *tiles;
    void *file;
    void **heap;

    func_ov021_02261f40(&data_ov021_02262474, data_ov021_02262174, 1, 0, 0);
    string = GameText_Get(0xc9);
    if (gSharedState.duelType == 1) {
        string = GameText_Get(gSharedState.gameNumber + 0xca);
    }
    heap = &data_02096f90;
    tiles = NNS_FndAllocFromExpHeapEx(*heap, 0x400, 4);
    if (tiles) {
        func_02007564(tiles, 0);
    }
    MI_CpuClearFast(tiles, 0x400);
    Text_Draw(&data_02093df0, string, tiles, 0, 2, 0xc);
    func_ov021_0226191c(tiles, 0x16000);
    data_ov021_022622e0.unk8c = data_02093df0.x;
    func_02007320((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(*heap, tiles);

    file = func_02006d98(data_ov021_02262188, 4);
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.layer = 4;
        load.file = file;
        load.tileOffset = -1;
        load.paletteOffset = 0x20;
        GraphicsLoad_Run(&load);
    }
    func_02006d70(file);
}
