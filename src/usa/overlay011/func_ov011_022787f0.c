#include "../game/ov011_shared.h"

extern int func_ov000_021bad44(int id, int index);
extern int func_ov000_021ba8e8(int id);
extern unsigned short func_ov000_021b96d8(int arg0, int index);
extern int func_ov000_021b975c(int id);
extern void func_ov011_0227d57c(int id);

void func_ov011_022787f0(void)
{
    Ov011_0226d06c *work = &data_ov011_02283eac;
    int index = data_ov011_0228feac.unk9f4_16 - 1;
    int id;
    int count;

    if (data_ov011_0228feac.unk9f4_16 == 0) {
        return;
    }
    switch (work->unkc9ec_16) {
    case 0:
        id = func_ov000_021bad44(index, work->unkc9ea);
        count = func_ov000_021ba8e8(index);
        break;
    case 2:
        id = func_ov000_021b96d8(index, (short)work->unkc9ec_0 + work->unkc9ea * 8);
        count = func_ov000_021b975c(index);
        break;
    default:
        return;
    }
    if (id != 0 && count != 0) {
        func_ov011_0227d57c(id);
    } else {
        func_ov011_0227d57c(0);
    }
}
