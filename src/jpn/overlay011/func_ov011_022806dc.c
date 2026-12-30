#include "../game/ov000_core.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

extern void func_ov000_021b8e44(Ov000_021bafcc *obj, int index, int frame);

int func_ov011_022806dc(Ov000Button *item) {
    Ov011_0227da00 *ptr = &data_ov011_02292660;
    int selected = 0;
    Ov000_021bafcc *obj;

    if (item->state == 1 || ptr->unkbfc_0 == item->id) {
        selected = 1;
    }
    obj = &ptr->unk1bc;
    if (selected) {
        ptr->unkbfc_0 = item->id;
    } else {
        func_ov000_021b8e44(obj, item->animation, 0);
    }
    if (item->frame != 0xff) {
        func_ov000_021b8e44(obj, item->animation, item->frame);
    } else {
        int active = 0;

        if (selected) {
            active = 1;
        }
        func_ov000_021b8e20(obj, item->animation, active);
    }
    return 0;
}
