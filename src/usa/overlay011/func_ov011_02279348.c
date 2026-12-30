#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

extern u8 data_ov011_022829d8[];

extern int func_ov011_022762e4(Ov000Object *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021b95c4(Ov000Object *obj, int x, int y);
extern int func_0202745c(int id);
extern void func_ov000_021b7f30(Ov000Object *obj);

int func_ov011_02279348(Ov011_02262328 *work, int message)
{
    int x = work->unk29c_4 + data_ov011_0228feac.unk9d8;
    int y = work->unk29c_12 + data_ov011_0228feac.unk9dc;
    Ov000Object *first = &work->unkdc;
    Ov000Object *second = &work->unk1b8;
    u8 *offset = data_ov011_022829d8;
    int count;

    switch (message) {
    case -2:
        func_ov000_021b9608(first, 0);
        func_ov000_021b9608(second, 0);
        break;
    case 1:
        break;
    case 2:
        count = work->unk29c_0;
        if (count > 1U) {
            func_ov011_022762e4(first, 0, 0x1e, count);
            func_ov000_021b95c4(first, (x + 9) << 12, (y + 8) << 12);
            func_ov000_021b9608(first, 1);
        } else {
            func_ov000_021b9608(first, 0);
        }
        count = func_0202745c(work->unk298);
        if (count < 3) {
            func_ov011_022762e4(second, 0, 0x36, count);
            func_ov000_021b95c4(second, (x - 5 + offset[0]) << 12, (y - 12 + offset[1]) << 12);
            func_ov000_021b9608(second, 1);
        } else {
            func_ov000_021b9608(second, 0);
        }
        return 1;
    case 5:
        func_ov000_021b95c4(first, (x - 2) << 12, (y + 8) << 12);
        func_ov000_021b95c4(second, (x + offset[0]) << 12, (y + offset[1]) << 12);
        return 1;
    case 10:
        func_ov000_021b7f30(first);
        func_ov000_021b7f30(second);
        return 1;
    default:
        return 1;
    }
    return 0;
}
