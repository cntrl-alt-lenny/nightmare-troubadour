#include "game/ov000_shared.h"

typedef struct {
    void *frame;
    int backwards;
    int active;
} AnimationControlView;

typedef struct {
    AnimationControlView control;
} CellAnimationView;

void func_ov000_021bafcc(Ov000_021bafcc *obj, int index, int active) {
    obj->unk8[index]->control.active = active;
}
