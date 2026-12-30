#include "game/ov000_core.h"
#include "game/ov000_object.h"

extern Ov000Object data_ov011_02279360[];
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);

int func_ov011_02264878(Ov000Button *param) {
    Ov000Object *obj = &data_ov011_02279360[param->animation];
    int x = param->x << 12;
    int y = param->y << 12;
    int isOne = 0;

    if (param->state == 1) {
        isOne = 1;
    }
    if (isOne) {
        y += 0x1000;
    }
    func_ov000_021bb654(obj, x, y);
    return 0;
}
