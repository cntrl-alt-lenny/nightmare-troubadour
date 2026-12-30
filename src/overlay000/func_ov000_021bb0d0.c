#include "game/ov000_object.h"

typedef struct {
    int unk0;
    Ov000Object unk4;
} Owner;

extern int func_ov000_021bb1ec(Ov000Object *obj);

int func_ov000_021bb0d0(Owner *owner) {
    return func_ov000_021bb1ec(&owner->unk4);
}
