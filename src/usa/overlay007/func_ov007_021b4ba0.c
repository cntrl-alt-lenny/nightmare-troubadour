#include "../game/ov007_shared.h"

typedef struct Script Script;

extern int Script_IsOpen(Script *script);

int func_ov007_021b4ba0(Ov007_021b8e90 *holder) {
    switch (holder->state) {
    case 0:
        if (holder->timer == 3) {
            func_ov007_021b4af0(holder);
            holder->state = 1;
            holder->timer = 0;
        }
        break;
    case 1:
        func_ov007_021b48dc(holder);
        if (Script_IsOpen(holder->script) == 0) {
            holder->script = 0;
            holder->state = 2;
            holder->timer = 0;
        }
        break;
    case 2:
        return 0;
    }
    holder->timer++;
    return 1;
}
