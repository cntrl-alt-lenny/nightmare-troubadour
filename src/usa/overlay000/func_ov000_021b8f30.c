#include "../game/ov000_shared.h"
#include "../game/scene2d.h"

typedef struct {
    AnimationControl control;
} CellAnimationView;

extern unsigned int NNS_G2dGetAnimCtrlCurrentFrame(AnimationControl *control);

unsigned int func_ov000_021b8f30(Ov000_021bafcc *obj, int index) {
    return NNS_G2dGetAnimCtrlCurrentFrame(&obj->unk8[index]->control);
}
