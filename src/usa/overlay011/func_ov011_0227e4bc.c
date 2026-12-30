#include "../game/ov000_object.h"

extern Ov000Object data_ov011_02294448;
extern Ov000Object data_ov011_02294524;
extern void func_ov000_021b7f30(Ov000Object *obj);
extern void func_ov000_021b95e0(Ov000Object *self, u32 value);

void func_ov011_0227e4bc(void) {
    void *obj;

    obj = &data_ov011_02294448;
    func_ov000_021b7f30(obj);
    func_ov000_021b95e0(obj, 0);
    obj = &data_ov011_02294524;
    func_ov000_021b7f30(obj);
    func_ov000_021b95e0(obj, 0);
}
