#include "../game/ov011_shared.h"

extern int func_ov011_02279770(Ov011_02262328 *entry, int count);
extern int func_ov011_02279348(Ov011_02262328 *entry, int count);
extern int func_ov011_0227953c(Ov011_0227269c *list, int count);

void func_ov011_02278e2c(void)
{
    Ov011_0226d06c *work = &data_ov011_02283eac;
    Ov011_0227269c *list = &data_ov011_022894dc;
    int i;

    for (i = 0; i < 40; i++) {
        func_ov011_02279770(&list->unk0[i], 10);
        func_ov011_02279348(&list->unk0[i], 10);
        list->unk0[i].unk298 = 0;
        list->unk0[i].unk29a = 0;
        list->unk0[i].unk29c_0 = 0;
    }
    func_ov011_0227953c(list, 10);
    list->unk69e8_9 = 15;
    work->unkc9f0_8 = 0;
}
