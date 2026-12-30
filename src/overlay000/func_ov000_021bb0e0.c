#include "game/ov000_object.h"
#include "game/ov000_shared.h"

typedef struct {
    Ov000_021bad70 *unk0;
    Ov000Object unk4;
    unsigned int unkE0_0 : 8;
    unsigned int unkE0_8 : 16;
    unsigned int unkE0_24 : 8;
} Owner;

extern void func_ov000_021baf78(Ov000_021bad70 *obj, int index);
extern unsigned int func_ov000_021bafdc(Ov000_021bad70 *obj, int index);
extern void func_ov000_021bad70(Ov000_021bad70 *obj, int index, Ov000TextureArea *dst);
extern void func_ov000_021bb5e4(Ov000Object *obj, Ov000TextureArea *src);
extern int func_ov000_021bb228(Ov000Object *obj);

int func_ov000_021bb0e0(Ov000_021bb0d0 *record) {
    Owner *owner = (Owner *)record;
    Ov000TextureArea frameData;
    Ov000_021bad70 *obj = owner->unk0;
    int index = owner->unkE0_0;
    unsigned int frame;

    func_ov000_021baf78(obj, index);
    frame = func_ov000_021bafdc(obj, index);
    if (frame != owner->unkE0_8) {
        func_ov000_021bad70(obj, index, &frameData);
        func_ov000_021bb5e4(&owner->unk4, &frameData);
        owner->unkE0_8 = frame;
    }
    return func_ov000_021bb228(&owner->unk4);
}
