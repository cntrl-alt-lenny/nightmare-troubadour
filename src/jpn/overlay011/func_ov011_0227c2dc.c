#include "../game/ov000_object.h"

extern Ov000Object data_ov011_02292268;
extern Ov000Object data_ov011_02292344;
extern void func_ov000_021b7e30(Ov000Object *obj);
extern void func_ov000_021b94e0(Ov000Object *self, u32 value);

void func_ov011_0227c2dc(void) {
    void *obj;

    obj = &data_ov011_02292268;
    func_ov000_021b7e30(obj);
    func_ov000_021b94e0(obj, 0);
    obj = &data_ov011_02292344;
    func_ov000_021b7e30(obj);
    func_ov000_021b94e0(obj, 0);
}
