#include "game/memory_clear.h"
#include "game/ov000_object.h"
#include "game/text.h"
#include <nnsys/fnd_heap.h>
#include "game/ov021_shared.h"
#include "game/ov000_core.h"

extern TextState data_02093df0;

extern void *data_02096f90;
extern const char data_ov021_02262154[];
extern const char data_ov021_02262164[];

extern void func_02007564(void *block, int group);
extern void func_ov021_0226191c(char *src, int offset);
extern void func_02007320(void *block);
extern void func_ov021_02261f40(Ov021_02262028 *arg0, const char *name, int arg2, int arg3, int arg4);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov021_022605d8(void) {
    Ov021SceneState *work = &data_ov021_022622e0;
    int i;
    char *tiles = NNS_FndAllocFromExpHeapEx(data_02096f90, 0x400, 4);

    if (tiles != 0) {
        func_02007564(tiles, 0);
    }
    for (i = 0; i < 2; i++) {
        MI_CpuClearFast(tiles, 0x400);
        Text_DrawWithOutline(&data_02093df0, GameText_Get(i + 0xcd), tiles, 1, 2, 12);
        func_ov021_0226191c(tiles, 0x16400 + i * 0x400);
        work->widths[i] = data_02093df0.x;
    }
    func_02007320((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(data_02096f90, tiles);
    func_ov021_02261f40(&work->unk194[2], data_ov021_02262154, 1, 0x1a400, 2);
    func_ov021_02261f40(&work->unk194[2], data_ov021_02262154, 2, 0x1a400, 2);
    func_ov021_02261f40(&work->unk194[3], data_ov021_02262164, 1, 0x1c400, -2);
    func_ov021_02261f40(&work->unk194[3], data_ov021_02262164, 2, 0x1c400, -2);
    MIi_CpuCopyFast(DB_OBJ_PALETTE(2), work->colours, 0x20);
}
