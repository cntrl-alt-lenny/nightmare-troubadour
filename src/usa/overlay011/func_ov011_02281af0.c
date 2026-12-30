#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

extern Ov000Object data_ov011_02293f0c[];
extern void func_ov011_02280fc8(Ov000Object *objs);
extern void *func_ov000_021b7008(void *arg);
extern void func_ov011_0227f260(void);
extern void func_ov011_0227e9e4(void);
extern void func_ov011_0227e4bc(void);

void func_ov011_02281af0(void) {
    Ov011_0227b6c8 *ptr;
    int i;

    data_ov011_02294508.unk32c_19 = 10;
    data_ov011_02294508.unk330 = 0;
    ptr = &data_ov011_02292508;
    func_ov011_02280fc8(data_ov011_02293f0c);
    for (i = 0; i < sizeof(ptr->unk22b0) / sizeof(ptr->unk22b0[0]); i++) {
        func_ov000_021b7008(ptr->unk22b0[i]);
    }
    func_ov011_0227f260();
    func_ov011_0227e9e4();
    if (ptr->unk2330 == 6) {
        func_ov011_0227e4bc();
    }
}
