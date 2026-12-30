#include "../game/ov003_shared.h"

extern int func_ov003_021b7428(Ov003_021bb3a8 *holder);
extern int func_ov003_021b705c(Ov003_021bb3a8 *holder);

int func_ov003_021b74b0(Ov003_021bb3a8 *holder) {
    switch (holder->state) {
    case 0:
        if (holder->timer == 3) {
            func_ov003_021b7428(holder);
            holder->state = 1;
            holder->timer = 0;
        }
        break;
    case 1:
        func_ov003_021b705c(holder);
        break;
    case 2:
        return 0;
    }
    holder->timer++;
    return 1;
}
