#include "game/ov000_object.h"

extern Ov000Object data_ov011_0227d608;
extern Ov000Object data_ov011_0227d6e4;
extern void func_ov000_021b9fdc(Ov000Object *obj);
extern void func_ov000_021bb68c(Ov000Object *self, u32 value);

void func_ov011_022674cc(void) {
    void *obj;

    obj = &data_ov011_0227d608;
    func_ov000_021b9fdc(obj);
    func_ov000_021bb68c(obj, 0);
    obj = &data_ov011_0227d6e4;
    func_ov000_021b9fdc(obj);
    func_ov000_021bb68c(obj, 0);
}
