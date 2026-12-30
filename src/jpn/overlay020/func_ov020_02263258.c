#include "../game/ov020_turn_view.h"
#include "../game/save.h"

extern void func_ov020_022632b8(void *arg0);
extern void func_ov020_0226318c(void *arg0, int arg1);

void func_ov020_02263258(void *arg0) {
    gSave.unk4_3 = gSave.unk4_3 == 0;
    func_ov020_022632b8(arg0);
    func_ov020_0226318c(arg0, data_ov020_0227f9cc.phase);
}
