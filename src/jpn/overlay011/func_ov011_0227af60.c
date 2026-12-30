#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_core.h"

extern int func_ov011_02273890(void);
extern void func_ov000_021b94a8(Ov000Object *obj, int x, int y);
extern int func_ov011_02274104(Ov000Object *obj, int, int, int);
extern int func_ov000_021b907c(Ov000Object *obj);
extern void func_ov000_021b8e44(Ov000_021bafcc *obj, int index, int frame);

int func_ov011_0227af60(Ov000Button *work) {
    Ov011_02279a78 *data = &data_ov011_0228e6d8;
    int selected = 0;
    Ov000_021bafcc *list;
    Ov000_021bb0d0 *entry;
    Ov000Object *obj;
    int x = work->x << 12;
    int y = work->y << 12;

    if (work->state == 1 || work->id == func_ov011_02273890()) {
        selected = 1;
    }
    if (work->id == 3) {
        if (selected) {
            y += 0x1000;
        }
        obj = &data->unk183c;
        func_ov000_021b94a8(obj, x, y);
        if (work->animation != selected) {
            work->animation = selected;
            func_ov011_02274104(obj, 0, selected + 0x13, 0);
        }
        func_ov000_021b907c(obj);
    } else {
        list = &data->unk1968;
        entry = &data->unk1984[work->id];

        if (selected) {
            y += 0x1000;
        } else {
            func_ov000_021b8e44(list, work->animation, 0);
        }
        func_ov000_021b94a8(&entry->unk4, x - 1, y);
        if (work->frame != 0xff) {
            func_ov000_021b8e44(list, work->animation, work->frame);
        } else {
            int active = 0;

            if (selected) {
                active = 1;
            }
            func_ov000_021b8e20(list, work->animation, active);
        }
    }
    return 0;
}
