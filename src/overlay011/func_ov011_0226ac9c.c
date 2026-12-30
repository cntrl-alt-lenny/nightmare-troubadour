#include "game/ov000_object.h"
#include "game/ov011_shared.h"

extern Ov011_0227d6c8 data_ov011_0227d6c8;
extern Ov000Object data_ov011_0227d0cc[];
extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern void func_ov011_0226a174(Ov000Object *objs);
extern void *func_ov000_021b90b4(void *arg);
extern void func_ov011_02268344(void);
extern void func_ov011_022679f4(void);
extern void func_ov011_022674cc(void);

void func_ov011_0226ac9c(void) {
    Ov011_0227b6c8 *ptr;
    int i;

    data_ov011_0227d6c8.unk32c_19 = 10;
    data_ov011_0227d6c8.unk330 = 0;
    ptr = &data_ov011_0227b6c8;
    func_ov011_0226a174(data_ov011_0227d0cc);
    for (i = 0; i < sizeof(ptr->unk22b0) / sizeof(ptr->unk22b0[0]); i++) {
        func_ov000_021b90b4(ptr->unk22b0[i]);
    }
    func_ov011_02268344();
    func_ov011_022679f4();
    if (ptr->unk2330 == 6) {
        func_ov011_022674cc();
    }
}
