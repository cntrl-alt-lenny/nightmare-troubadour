#include "game/ov010_shared.h"
#include "game/script_player.h"

extern int func_ov010_021bea8c(Ov010_021bea8c *holder);
extern int func_ov010_021be908(Ov010_021bea8c *holder);
extern int func_0201edf0(Script *script);

int func_ov010_021beb34(Ov010_021bea8c *holder) {
    Script_GetSharedValue(0);
    switch (holder->state) {
    case 0:
        if (holder->timer == 3) {
            func_ov010_021bea8c(holder);
            holder->state = 1;
            holder->timer = 0;
        }
        break;
    case 1:
        if (func_0201edf0(holder->script) == 0) {
            holder->script = 0;
            holder->state = 2;
            holder->timer = 0;
        } else {
            func_ov010_021be908(holder);
        }
        break;
    case 2:
        return 0;
    }
    holder->timer++;
    return 1;
}
