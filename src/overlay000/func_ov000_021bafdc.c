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

extern unsigned int NNS_G2dGetAnimCtrlCurrentFrame(AnimationControl *control);

unsigned int func_ov000_021bafdc(Object *obj, int index) {
    return NNS_G2dGetAnimCtrlCurrentFrame(&obj->unk8[index]->control);
}
