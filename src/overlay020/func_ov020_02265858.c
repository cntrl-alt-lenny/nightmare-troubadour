#include "game/main_shared.h"
#include "game/ov020_shared.h"

extern Main_02096fa8 data_02096fa8;
extern Ov020DuelView data_ov020_0228204c;
extern void func_ov020_022658b8(void *arg0);
extern void func_ov020_0226578c(void *arg0, int arg1);

void func_ov020_02265858(void *arg0) {
    data_02096fa8.unk4_3 = data_02096fa8.unk4_3 == 0;
    func_ov020_022658b8(arg0);
    func_ov020_0226578c(arg0, data_ov020_0228204c.phase);
}
