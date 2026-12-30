#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

extern u16 func_ov011_02279ff0(void);
extern int func_ov000_021ba8e8(int id);
extern int func_ov000_021bad44(int id, int index);
extern int func_ov011_0227af54(Ov011Row *obj, int step);
extern int func_ov011_0227b03c(Ov011Row *obj, int step);
extern int func_ov011_0227a6c0(Ov011Row *obj, int step);
extern void func_ov000_021b95e0(Ov000Object *self, u32 value);
extern void func_ov011_02279d1c(Ov011Row *obj, u32 value);
extern void func_ov011_0227acb4(Ov011Row *obj, int all);

void func_ov011_02279978(void) {
    Ov011_0226d06c *work = &data_ov011_02283eac;
    int i;
    int start;
    int id;
    int row;
    int j;
    int step;
    int flags;
    int shift;
    int done;
    Ov011Row *obj;
    int count;
    int first;

    step = data_ov011_0228feac.unk9f0_0;
    if (step <= 0) {
        return;
    }
    start = func_ov011_02279ff0();
    id = work->unkc9f4_16 - 1;
    count = func_ov000_021ba8e8(id) > 4 ? 4 : func_ov000_021ba8e8(id);
    done = 0;
    first = start % 4;
    row = first;
    work->unkc9f0_16 = first;
    if (func_ov000_021ba8e8(id) - start > 0 && func_ov000_021ba8e8(id) - start < 4) {
        count = func_ov000_021ba8e8(id) - start;
    }
    for (i = 0; i < count; i++) {
        int index;
        int mode;

        obj = &work->unk0[row];
        shift = 0;
        flags = 0;
        index = start + i;
        obj->unk1584 = func_ov000_021bad44(id, index);
        obj->unk0[0].unkCC = obj->unk1584 | (u16)index << 16;
        mode = work->unkc9f4_30;
        if (mode != 0 || obj->unk1584 != obj->unk1586) {
            switch (mode) {
            case 0:
            case 1:
                flags |= func_ov011_0227af54(obj, step);
                flags |= func_ov011_0227b03c(obj, step) << 1;
                shift += 2;
            case 2:
                flags |= func_ov011_0227a6c0(obj, step) << shift++;
                break;
            }
            if (flags == (1 << shift) - 1) {
                obj->unk1586 = obj->unk1584;
                for (j = 0; j < 25; j++) {
                    func_ov000_021b95e0(&obj->unk0[j], 1);
                }
                done++;
            }
        } else {
            func_ov011_02279d1c(obj, 1);
            done++;
        }
        row = (row + 1) % 4;
    }
    if (done == count) {
        step = 0;
        for (i = 0; i < count; i++) {
            obj = &work->unk0[first];
            obj->unk1589 = i * 0x24;
            func_ov011_0227acb4(obj, 0);
            first = (first + 1) % 4;
        }
        row = (start + count) % 4;
        for (; count < 4; count++) {
            func_ov011_02279d1c(&work->unk0[row], 0);
            row = (row + 1) % 4;
        }
        work->unkc9f4_30 = 0;
    } else {
        step++;
    }
    work->unkc9f0_0 = (u8)step;
}
