#include "game/ov000_object.h"

struct G3dModel;
extern void func_0203aad4(struct G3dModel *model, int value);

void func_ov000_021bb710(Ov000Object *obj, int value) {
    func_0203aad4(obj->unk54, value);
}
