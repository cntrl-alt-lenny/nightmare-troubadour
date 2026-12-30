typedef struct CellAnimation CellAnimation;

typedef struct {
    char pad0[8];
    CellAnimation **unk8;
} Object;

extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);

void func_ov000_021baff0(Object *obj, int index, int frame) {
    G2d_ApplyCellFrame(obj->unk8[index], (unsigned short)frame);
}
