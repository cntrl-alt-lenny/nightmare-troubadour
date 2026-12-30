#include "game/ov011_shared.h"

extern Ov011_0227269c data_ov011_0227269c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern int func_ov011_02262750(Ov011_02262328 *entry, int count);
extern int func_ov011_02262328(Ov011_02262328 *entry, int count);
extern int func_ov011_0226251c(Ov011_0227269c *list, int count);

void func_ov011_02261e0c(void)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov011_0227269c *list = &data_ov011_0227269c;
    int i;

    for (i = 0; i < 40; i++) {
        func_ov011_02262750(&list->unk0[i], 10);
        func_ov011_02262328(&list->unk0[i], 10);
        list->unk0[i].unk298 = 0;
        list->unk0[i].unk29a = 0;
        list->unk0[i].unk29c_0 = 0;
    }
    func_ov011_0226251c(list, 10);
    list->unk69e8_9 = 15;
    work->unkc9f0_8 = 0;
}
