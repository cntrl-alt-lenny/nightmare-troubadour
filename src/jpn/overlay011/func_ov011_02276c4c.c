#include "../game/ov011_shared.h"

extern int func_ov011_02277590(Ov011_02262328 *entry, int count);
extern int func_ov011_02277168(Ov011_02262328 *entry, int count);
extern int func_ov011_0227735c(Ov011_0227269c *list, int count);

void func_ov011_02276c4c(void)
{
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    Ov011_0227269c *list = &data_ov011_022872fc;
    int i;

    for (i = 0; i < 40; i++) {
        func_ov011_02277590(&list->unk0[i], 10);
        func_ov011_02277168(&list->unk0[i], 10);
        list->unk0[i].unk298 = 0;
        list->unk0[i].unk29a = 0;
        list->unk0[i].unk29c_0 = 0;
    }
    func_ov011_0227735c(list, 10);
    list->unk69e8_9 = 15;
    work->unkc9f0_8 = 0;
}
