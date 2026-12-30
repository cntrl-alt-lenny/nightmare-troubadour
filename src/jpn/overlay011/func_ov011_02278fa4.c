#include "../game/ov000_object.h"
#include "../game/ov000_core.h"
#include <nitro/mi.h>
#include "../game/ov011_shared.h"
#include "../game/ov011_work.h"
#include "../game/save.h"
#include "../game/ov000_shared.h"

typedef struct Model Model;

extern void *func_ov000_021bba14(void);
extern void func_ov000_021b916c(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021b9520(Ov000Object *self, u32 value);
extern void func_ov011_0227956c(int index, int value);
extern int func_ov011_02274104(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b94a8(Ov000Object *self, int x, int y);
extern void func_ov000_021b9038(Ov000Object *obj, void (*callback)(Ov000Object *));
extern void func_02038a68(Model *model, int value);
extern void func_02038948(G3dModel *model, int value);
extern int func_ov011_022796b8(Ov000Button *param);
extern void func_ov011_02279764(Ov000Object *obj);

void func_ov011_02278fa4(void)
{
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    Ov011_0227906c *state = &data_ov011_0228dccc;
    Ov011Row *row = work->unk0;
    Ov000Button *buttons;
    Ov011_0227269c *list;
    u32 i;
    int j;
    Ov011_02262328 *entry;
    Ov000Object *obj;

    MI_CpuClear32(&data_ov011_02281ccc, sizeof(data_ov011_02281ccc));
    data_ov011_0228e5cc.unkf4 = 0xffff;
    state->unk9d8 = 46;
    state->unk9dc = 16;
    state->unk9e0 = 108;
    state->unk9ec_20 = 15;
    state->unk18_9 = 15;
    work->unkc9ec_16 = gSave.unk4_4 ? 2 : 0;
    switch (data_ov011_02280f44.unkd40) {
    case 0:
        work->unkc9f4_16 = 2;
        work->unkc9f8[0] = work->unkc9f8[1] = work->unkc9f8[2] = 1;
        work->unkc9f8[3] = work->unkc9f8[4] = 0;
        break;
    case 1:
        work->unkc9f4_16 = 2;
        work->unkc9f8[1] = work->unkc9f8[2] = 1;
        work->unkc9f8[0] = work->unkc9f8[3] = work->unkc9f8[4] = 0;
        break;
    case 2:
        work->unkc9f4_16 = 1;
        work->unkc9f8[0] = work->unkc9f8[4] = 1;
        work->unkc9f8[1] = work->unkc9f8[2] = work->unkc9f8[3] = 0;
        break;
    }
    work->unkc9f4_19 = work->unkc9f4_16;
    for (i = 0; i < 4; i++, row++) {
        row->unk1589 = i * 36;
        obj = row->unk0;
        for (j = 0; j < 25; obj++, j++) {
            if (j == 0) {
                func_ov000_021b916c(obj, func_ov000_021bba14());
                func_ov000_021b9520(obj, 1);
            } else {
                func_ov000_021b916c(obj, 0);
                func_ov000_021b9520(obj, 1);
            }
            func_ov000_021b9508(obj, 0);
            func_ov000_021b942c(obj, work->unkc9e0);
        }
    }
    obj = work->unkc01c;
    func_ov000_021b916c(&obj[1], 0);
    func_ov000_021b916c(&obj[0], 0);
    func_ov000_021b916c(&obj[2], 0);
    func_ov000_021b9520(&obj[1], 1);
    func_ov000_021b9520(&obj[0], 1);
    func_ov000_021b9520(&obj[2], 1);

    buttons = work->unkc2cc;
    func_ov011_0227956c(work->unkc9f4_16, 1);
    work->unkc588_0 = 3;
    func_ov000_021b44d8(&buttons[0], 240, 16, 16, 16);
    func_ov000_021b44c4(&buttons[0], func_ov011_022796b8);
    func_ov000_021b44cc(&buttons[0], 0, 0);
    func_ov000_021b44d8(&buttons[1], 240, 147, 16, 16);
    func_ov000_021b44c4(&buttons[1], func_ov011_022796b8);
    func_ov000_021b44cc(&buttons[1], 1, 0);

    for (i = 0; i < 3; i++) {
        obj = &work->unkc2f4[i];
        func_ov000_021b916c(obj, 0);
        func_ov011_02274104(obj, 0, i + 13, 0);
        func_ov000_021b94a8(obj, 240 << 12, 16 << 12);
        func_ov000_021b942c(obj, work->unkc9e0);
        func_ov000_021b9508(obj, 1);
    }
    for (i = 0; i < 4; i++) {
        obj = &work->unkc58c[i];
        func_ov000_021b916c(obj, 0);
        func_ov011_02274104(obj, 0, 26, 0);
        func_ov000_021b942c(obj, 9);
        func_ov000_021b9508(obj, 1);
    }

    for (i = 0; i < 40; i++) {
        Ov000Object *second;
        Ov000Object *third;

        entry = &work->unk5630.unk0[i];
        func_ov000_021b916c(&entry->unk0, func_ov000_021bba14());
        func_ov000_021b9508(&entry->unk0, 0);
        func_ov000_021b942c(&entry->unk0, work->unkc9e0);
        func_ov000_021b9038(&entry->unk0, func_ov011_02279764);
        second = &entry->unkdc;
        func_ov000_021b916c(second, 0);
        func_ov000_021b9508(second, 0);
        func_ov000_021b942c(second, 104);
        func_ov000_021b9520(second, 1);
        third = &entry->unk1b8;
        func_ov000_021b916c(third, 0);
        func_ov000_021b9508(third, 0);
        func_ov000_021b942c(third, 104);
        func_ov000_021b9520(third, 1);
    }
    list = &work->unk5630;
    func_ov000_021b916c(&list->unk6900, 0);
    func_ov000_021b9520(&list->unk6900, 1);

    obj = &work->unkc8fc;
    func_ov000_021b916c(obj, func_ov000_021bba14());
    func_02038a68(obj->unk54, 0x7fff);
    func_02038948(obj->unk54, 24);
    func_ov000_021b9508(obj, 0);
}
