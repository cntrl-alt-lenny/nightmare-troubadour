typedef struct {
    void *frame;
    int backwards;
    int active;
} AnimationControl;

typedef struct {
    AnimationControl control;
} CellAnimation;

typedef struct {
    char pad0[8];
    CellAnimation **unk8;
} Object;

void func_ov000_021bafcc(Object *obj, int index, int active) {
    obj->unk8[index]->control.active = active;
}
