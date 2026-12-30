#include "game/ov010_shared.h"
#include "game/script_player.h"

int func_ov010_021beb34(Ov010_021bea8c *holder) {
    Script_GetSharedValue(0);
    switch (holder->state) {
    case 0:
        if (holder->unk8 == 3) {
            func_ov010_021bea8c(holder);
            holder->state = 1;
            holder->unk8 = 0;
        }
        break;
    case 1:
        if (Script_IsOpen(holder->script) == 0) {
            holder->script = 0;
            holder->state = 2;
            holder->unk8 = 0;
        } else {
            func_ov010_021be908(holder);
        }
        break;
    case 2:
        return 0;
    }
    holder->unk8++;
    return 1;
}
