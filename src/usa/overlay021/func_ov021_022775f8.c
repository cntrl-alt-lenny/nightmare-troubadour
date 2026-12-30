#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/text.h"
#include <nnsys/fnd_heap.h>
#include "../game/ov021_shared.h"
#include "../game/ov000_core.h"

extern TextState data_02092530;

extern void *data_020956d0;
extern const char data_ov021_02279174[];
extern const char data_ov021_02279184[];

extern void func_02007488(void *block, int group);
extern void func_ov021_0227893c(char *src, int offset);
extern void func_02007244(void *block);
extern void func_ov021_02278f5c(Ov021_02262028 *arg0, const char *name, int arg2, int arg3, int arg4);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov021_022775f8(void) {
    Ov021SceneState *work = &data_ov021_022792e0;
    int i;
    char *tiles = NNS_FndAllocFromExpHeapEx(data_020956d0, 0x400, 4);

    if (tiles != 0) {
        func_02007488(tiles, 0);
    }
    for (i = 0; i < 2; i++) {
        MI_CpuClearFast(tiles, 0x400);
        Text_DrawWithOutline(&data_02092530, GameText_Get(i + 0xcd), tiles, 1, 2, 12);
        func_ov021_0227893c(tiles, 0x16400 + i * 0x400);
        work->widths[i] = data_02092530.x;
    }
    func_02007244((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(data_020956d0, tiles);
    func_ov021_02278f5c(&work->unk194[2], data_ov021_02279174, 1, 0x1a400, 2);
    func_ov021_02278f5c(&work->unk194[2], data_ov021_02279174, 2, 0x1a400, 2);
    func_ov021_02278f5c(&work->unk194[3], data_ov021_02279184, 1, 0x1c400, -2);
    func_ov021_02278f5c(&work->unk194[3], data_ov021_02279184, 2, 0x1c400, -2);
    MIi_CpuCopyFast(DB_OBJ_PALETTE(2), work->colours, 0x20);
}
