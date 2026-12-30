#include "../game/main_shared.h"
#include "../game/ov008_shared.h"

extern u32 func_02006488(void);
extern int func_0202010c(int, int);
extern int func_ov008_021b47f8(Ov008_021b6980 *arg0);

int func_ov008_021b48e0(Ov008_021b6980 *arg0) {
    u16 keys = data_02093340.unk44;

    if (arg0->unkc == 0) {
        if ((keys & 3) || func_02006488()) {
            func_0202010c(0, Script_GetSharedValue(0) | 1);
        }
    }
    if (arg0->unkc > 0) {
        arg0->unkc--;
    }
    if (arg0->unk10 >= 0) {
        arg0->unk10++;
        if (arg0->unk10 > 100) {
            arg0->unk10 = 100;
        }
        func_ov008_021b47f8(arg0);
    }
    return 1;
}
