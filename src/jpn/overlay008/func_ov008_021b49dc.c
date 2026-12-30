#include "../game/ov008_shared.h"
#include "../game/script_player.h"

extern int func_ov008_021b4970(Ov008_021b6980 *holder);

extern int func_ov008_021b4790(Ov008_021b6980 *arg0, int show);
extern int func_ov008_021b46f8(Ov008_021b6980 *arg0);
extern int func_ov008_021b453c(Ov008_021b6980 *arg0);
extern int func_ov008_021b48e0(Ov008_021b6980 *arg0);

int func_ov008_021b49dc(Ov008_021b6980 *arg0) {
    switch (arg0->state) {
    case 0:
        if (arg0->timer == 3) {
            func_ov008_021b4970(arg0);
            arg0->unkc = 480;
            arg0->state = 2;
            arg0->timer = 0;
        }
        break;
    case 2:
        if (arg0->timer == 300) {
            func_ov008_021b4790(arg0, 1);
            func_ov008_021b46f8(arg0);
            func_ov008_021b453c(arg0);
            arg0->unk10 = 0;
        }
        func_ov008_021b48e0(arg0);
        if (Script_GetSharedValue(0) & 1) {
            arg0->state = 3;
            arg0->timer = 0;
        }
        break;
    case 3:
        if (arg0->timer == 25) {
            func_ov008_021b4790(arg0, 0);
        }
        if (Script_IsOpen(arg0->script) == 0) {
            arg0->script = 0;
            arg0->state = 4;
            arg0->timer = 0;
        }
        break;
    case 4:
        return 0;
    }
    arg0->timer++;
    return 1;
}
