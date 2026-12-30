#include "../game/ov000_shared.h"
#include "../game/scene2d.h"

extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);

void func_ov000_021b8e44(Ov000_021bafcc *obj, int index, int frame) {
    G2d_ApplyCellFrame(obj->unk8[index], (unsigned short)frame);
}
