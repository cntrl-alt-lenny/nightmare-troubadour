typedef struct CellAnimation CellAnimation;

typedef struct {
    char pad0[8];
    CellAnimation **unk8;
    char padC[8];
    int unk14;
} Object;

extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);

void func_ov000_021baf78(Object *obj, int index) {
    NNS_G2dTickCellAnimation(obj->unk8[index], obj->unk14);
}
