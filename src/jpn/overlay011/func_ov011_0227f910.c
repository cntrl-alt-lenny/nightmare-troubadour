#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

extern Ov000Object data_ov011_02291d2c[];
extern void func_ov011_0227ede8(Ov000Object *objs);
extern void *func_ov000_021b6f08(void *arg);
extern void func_ov011_0227d080(void);
extern void func_ov011_0227c804(void);
extern void func_ov011_0227c2dc(void);

void func_ov011_0227f910(void) {
    Ov011_0227b6c8 *ptr;
    int i;

    data_ov011_02292328.unk32c_19 = 10;
    data_ov011_02292328.unk330 = 0;
    ptr = &data_ov011_02290328;
    func_ov011_0227ede8(data_ov011_02291d2c);
    for (i = 0; i < sizeof(ptr->unk22b0) / sizeof(ptr->unk22b0[0]); i++) {
        func_ov000_021b6f08(ptr->unk22b0[i]);
    }
    func_ov011_0227d080();
    func_ov011_0227c804();
    if (ptr->unk2330 == 6) {
        func_ov011_0227c2dc();
    }
}
