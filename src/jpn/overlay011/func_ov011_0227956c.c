#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

extern int func_ov000_021ba7e8(int id);
extern int func_ov000_021b965c(int id);

void func_ov011_0227956c(int index, int value)
{
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    void *list = &data_ov011_0228df84;
    int first = func_ov000_021b4a28(list);
    int rows = 0;
    int count = 0;

    switch (data_ov011_0228dccc.unk9ec_16) {
    case 0:
        count = func_ov000_021ba7e8(index - 1);
        rows = 4;
        break;
    case 2:
        count = (func_ov000_021b965c(index - 1) + 7) / 8;
        rows = 5;
        break;
    }
    func_ov000_021b4b2c(list, 0xf0, 0x10, 0x10, 0x90, 0xd, 0x18, count, rows);
    switch (value) {
    case 0:
        if (first > count - rows) {
            first = count - rows;
        }
        if (first < 0) {
            first = 0;
        }
        func_ov000_021b4a20(list, first);
        break;
    case 1:
    case 2:
        func_ov000_021b4a20(list, 0);
        work->unkc9ea = 0;
        if (count == 0) {
            work->unkc9ec = -1;
        } else {
            work->unkc9ec = 0;
        }
        break;
    }
    if (count <= rows) {
        func_ov000_021b4a30(list, 0);
    }
}
