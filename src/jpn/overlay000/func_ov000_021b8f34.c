#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

extern void func_ov000_021b8dcc(Ov000_021bafcc *obj, int index);
extern unsigned int func_ov000_021b8e30(Ov000_021bafcc *obj, int index);
extern void func_ov000_021b8bc4(Ov000_021bafcc *obj, int index, Ov000TextureArea *dst);
extern void func_ov000_021b9438(Ov000Object *obj, Ov000TextureArea *src);
extern int func_ov000_021b907c(Ov000Object *obj);

int func_ov000_021b8f34(Ov000_021bb0d0 *owner) {
    Ov000TextureArea frameData;
    Ov000_021bafcc *obj = owner->unk0;
    int index = owner->unkE0_0;
    unsigned int frame;

    func_ov000_021b8dcc(obj, index);
    frame = func_ov000_021b8e30(obj, index);
    if (frame != owner->unkE0_8) {
        func_ov000_021b8bc4(obj, index, &frameData);
        func_ov000_021b9438(&owner->unk4, &frameData);
        owner->unkE0_8 = frame;
    }
    return func_ov000_021b907c(&owner->unk4);
}
