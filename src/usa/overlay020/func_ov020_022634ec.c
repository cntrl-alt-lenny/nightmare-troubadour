#include "../game/ov020_turn_view.h"
#include "../game/save.h"

extern void func_ov020_0226354c(void *arg0);
extern void func_ov020_02263420(void *arg0, int arg1);

void func_ov020_022634ec(void *arg0) {
    gSave.unk4_3 = gSave.unk4_3 == 0;
    func_ov020_0226354c(arg0);
    func_ov020_02263420(arg0, data_ov020_0227fc6c.phase);
}
