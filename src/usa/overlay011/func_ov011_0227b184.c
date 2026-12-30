#include "../game/ov000_object.h"
#include "../game/ov000_core.h"
#include <nitro/mi.h>
#include "../game/ov011_shared.h"
#include "../game/ov011_work.h"
#include "../game/save.h"
#include "../game/ov000_shared.h"

typedef struct Model Model;

extern void *func_ov000_021bbb10(void);
extern void func_ov000_021b926c(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021b9620(Ov000Object *self, u32 value);
extern void func_ov011_0227b74c(int index, int value);
extern int func_ov011_022762e4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b95a8(Ov000Object *self, int x, int y);
extern void func_ov000_021b9138(Ov000Object *obj, void (*callback)(Ov000Object *));
extern void func_02038aa8(Model *model, int value);
extern void func_02038988(G3dModel *model, int value);
extern int func_ov011_0227b898(Ov000Button *param);
extern void func_ov011_0227b944(Ov000Object *obj);

void func_ov011_0227b184(void)
{
    Ov011_0226d06c *work = &data_ov011_02283eac;
    Ov011_0227906c *state = &data_ov011_0228feac;
    Ov011Row *row = work->unk0;
    Ov000Button *buttons;
    Ov011_0227269c *list;
    u32 i;
    int j;
    Ov011_02262328 *entry;
    Ov000Object *obj;

    MI_CpuClear32(&data_ov011_02283eac, sizeof(data_ov011_02283eac));
    data_ov011_022907ac.unkf4 = 0xffff;
    state->unk9d8 = 46;
    state->unk9dc = 16;
    state->unk9e0 = 108;
    state->unk9ec_20 = 15;
    state->unk18_9 = 15;
    work->unkc9ec_16 = gSave.unk4_4 ? 2 : 0;
    switch (data_ov011_02283124.unkd40) {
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
                func_ov000_021b926c(obj, func_ov000_021bbb10());
                func_ov000_021b9620(obj, 1);
            } else {
                func_ov000_021b926c(obj, 0);
                func_ov000_021b9620(obj, 1);
            }
            func_ov000_021b9608(obj, 0);
            func_ov000_021b952c(obj, work->unkc9e0);
        }
    }
    obj = work->unkc01c;
    func_ov000_021b926c(&obj[1], 0);
    func_ov000_021b926c(&obj[0], 0);
    func_ov000_021b926c(&obj[2], 0);
    func_ov000_021b9620(&obj[1], 1);
    func_ov000_021b9620(&obj[0], 1);
    func_ov000_021b9620(&obj[2], 1);

    buttons = work->unkc2cc;
    func_ov011_0227b74c(work->unkc9f4_16, 1);
    work->unkc588_0 = 3;
    func_ov000_021b45d8(&buttons[0], 240, 16, 16, 16);
    func_ov000_021b45c4(&buttons[0], func_ov011_0227b898);
    func_ov000_021b45cc(&buttons[0], 0, 0);
    func_ov000_021b45d8(&buttons[1], 240, 147, 16, 16);
    func_ov000_021b45c4(&buttons[1], func_ov011_0227b898);
    func_ov000_021b45cc(&buttons[1], 1, 0);

    for (i = 0; i < 3; i++) {
        obj = &work->unkc2f4[i];
        func_ov000_021b926c(obj, 0);
        func_ov011_022762e4(obj, 0, i + 13, 0);
        func_ov000_021b95a8(obj, 240 << 12, 16 << 12);
        func_ov000_021b952c(obj, work->unkc9e0);
        func_ov000_021b9608(obj, 1);
    }
    for (i = 0; i < 4; i++) {
        obj = &work->unkc58c[i];
        func_ov000_021b926c(obj, 0);
        func_ov011_022762e4(obj, 0, 26, 0);
        func_ov000_021b952c(obj, 9);
        func_ov000_021b9608(obj, 1);
    }

    for (i = 0; i < 40; i++) {
        Ov000Object *second;
        Ov000Object *third;

        entry = &work->unk5630.unk0[i];
        func_ov000_021b926c(&entry->unk0, func_ov000_021bbb10());
        func_ov000_021b9608(&entry->unk0, 0);
        func_ov000_021b952c(&entry->unk0, work->unkc9e0);
        func_ov000_021b9138(&entry->unk0, func_ov011_0227b944);
        second = &entry->unkdc;
        func_ov000_021b926c(second, 0);
        func_ov000_021b9608(second, 0);
        func_ov000_021b952c(second, 104);
        func_ov000_021b9620(second, 1);
        third = &entry->unk1b8;
        func_ov000_021b926c(third, 0);
        func_ov000_021b9608(third, 0);
        func_ov000_021b952c(third, 104);
        func_ov000_021b9620(third, 1);
    }
    list = &work->unk5630;
    func_ov000_021b926c(&list->unk6900, 0);
    func_ov000_021b9620(&list->unk6900, 1);

    obj = &work->unkc8fc;
    func_ov000_021b926c(obj, func_ov000_021bbb10());
    func_02038aa8(obj->unk54, 0x7fff);
    func_02038988(obj->unk54, 24);
    func_ov000_021b9608(obj, 0);
}
