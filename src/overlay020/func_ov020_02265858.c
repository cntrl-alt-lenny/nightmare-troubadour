#include "game/ov020_turn_view.h"
#include "game/save.h"

extern void func_ov020_022658b8(void *arg0);
extern void func_ov020_0226578c(void *arg0, int arg1);

void func_ov020_02265858(void *arg0) {
    gSave.unk4_3 = gSave.unk4_3 == 0;
    func_ov020_022658b8(arg0);
    func_ov020_0226578c(arg0, data_ov020_0228204c.phase);
}
