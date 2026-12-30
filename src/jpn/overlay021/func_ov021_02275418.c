#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/text.h"
#include <nnsys/fnd_heap.h>
#include "../game/ov021_shared.h"
#include "../game/ov000_core.h"

extern TextState data_020924d0;

extern void *data_02095670;
extern const char data_ov021_02276f94[];
extern const char data_ov021_02276fa4[];

extern void func_02007458(void *block, int group);
extern void func_ov021_0227675c(char *src, int offset);
extern void func_02007214(void *block);
extern void func_ov021_02276d7c(Ov021_02262028 *arg0, const char *name, int arg2, int arg3, int arg4);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov021_02275418(void) {
    Ov021SceneState *work = &data_ov021_02277100;
    int i;
    char *tiles = NNS_FndAllocFromExpHeapEx(data_02095670, 0x400, 4);

    if (tiles != 0) {
        func_02007458(tiles, 0);
    }
    for (i = 0; i < 2; i++) {
        MI_CpuClearFast(tiles, 0x400);
        Text_DrawWithOutline(&data_020924d0, GameText_Get(i + 0xcd), tiles, 1, 2, 12);
        func_ov021_0227675c(tiles, 0x16400 + i * 0x400);
        work->widths[i] = data_020924d0.x;
    }
    func_02007214((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(data_02095670, tiles);
    func_ov021_02276d7c(&work->unk194[2], data_ov021_02276f94, 1, 0x1a400, 2);
    func_ov021_02276d7c(&work->unk194[2], data_ov021_02276f94, 2, 0x1a400, 2);
    func_ov021_02276d7c(&work->unk194[3], data_ov021_02276fa4, 1, 0x1c400, -2);
    func_ov021_02276d7c(&work->unk194[3], data_ov021_02276fa4, 2, 0x1c400, -2);
    MIi_CpuCopyFast(DB_OBJ_PALETTE(2), work->colours, 0x20);
}
