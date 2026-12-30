#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

extern void func_ov000_021b8ecc(Ov000_021bafcc *obj, int index);
extern unsigned int func_ov000_021b8f30(Ov000_021bafcc *obj, int index);
extern void func_ov000_021b8cc4(Ov000_021bafcc *obj, int index, Ov000TextureArea *dst);
extern void func_ov000_021b9538(Ov000Object *obj, Ov000TextureArea *src);
extern int func_ov000_021b917c(Ov000Object *obj);

int func_ov000_021b9034(Ov000_021bb0d0 *owner) {
    Ov000TextureArea frameData;
    Ov000_021bafcc *obj = owner->unk0;
    int index = owner->unkE0_0;
    unsigned int frame;

    func_ov000_021b8ecc(obj, index);
    frame = func_ov000_021b8f30(obj, index);
    if (frame != owner->unkE0_8) {
        func_ov000_021b8cc4(obj, index, &frameData);
        func_ov000_021b9538(&owner->unk4, &frameData);
        owner->unkE0_8 = frame;
    }
    return func_ov000_021b917c(&owner->unk4);
}
