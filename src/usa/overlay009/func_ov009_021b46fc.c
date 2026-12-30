#include "../game/ov009_shared.h"
#include "../game/script_player.h"

extern int func_ov009_021b46bc(Ov009_021b6954 *holder);
extern int func_ov009_021b460c(Ov009_021b6954 *holder);

int func_ov009_021b46fc(Ov009_021b6954 *holder) {
    Script_GetSharedValue(0);
    switch (holder->state) {
    case 0:
        if (holder->timer == 3) {
            func_ov009_021b46bc(holder);
            holder->unkC = 0x96;
            holder->state = 1;
            holder->timer = 0;
        }
        break;
    case 1:
        if (Script_IsOpen(holder->script) == 0) {
            holder->script = 0;
            holder->state = 2;
            holder->timer = 0;
        } else {
            func_ov009_021b460c(holder);
        }
        break;
    case 2:
        return 0;
    }
    holder->timer++;
    return 1;
}
