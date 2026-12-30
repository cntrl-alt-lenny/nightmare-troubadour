#include "../game/ov000_object.h"

struct G3dModel;
extern void func_02038948(struct G3dModel *model, int value);

void func_ov000_021b9564(Ov000Object *obj, int value) {
    func_02038948(obj->unk54, value);
}
