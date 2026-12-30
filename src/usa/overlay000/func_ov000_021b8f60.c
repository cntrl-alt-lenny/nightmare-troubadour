#include <nnsys/fnd_heap.h>
#include "game/animation_bank.h"
#include "../game/library_objects.h"
#include "../game/main_shared.h"
#include "../game/scene2d.h"
#include "../game/ov000_shared.h"

extern void *func_0201bdb8(G2dCellBank **out, const char *path);
extern void *func_0201bd54(AnimationBank **out, const char *path);
extern CellAnimation *func_0201be2c(int arg0);
extern void DC_StoreAll(void);
extern void func_02007488(void *arg0, int arg1);

void func_ov000_021b8f60(Ov000_021bafcc *arg0, const char *arg1, const char *arg2)
{
    int i;
    int count;
    AnimationBank *bank;
    G2dCellBank *cellBank;
    CellAnimation **animations;
    CellAnimation **allocated;

    arg0->unkC = func_0201bdb8(&arg0->unk4, arg1);
    arg0->unk10 = func_0201bd54(&arg0->unk0, arg2);
    DC_StoreAll();
    bank = arg0->unk0;
    cellBank = arg0->unk4;
    count = bank->count;
    allocated = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, count * 4, 4);
    if (allocated != 0)
        func_02007488(allocated, 0);
    arg0->unk8 = allocated;
    animations = arg0->unk8;
    for (i = 0; i < count; i++) {
        animations[i] = func_0201be2c(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(bank, (unsigned short)i), cellBank);
    }
    DC_StoreAll();
}
