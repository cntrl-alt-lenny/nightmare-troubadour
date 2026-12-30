#include "../game/ov009_shared.h"
#include "../game/script_player.h"

extern const u32 data_020693c0[];

int func_ov009_021b46bc(Ov009_021b6954 *holder) {
    if (holder->script == 0) {
        holder->script = func_0201ef88(data_020693c0);
        Script_Start(holder->script);
    }
    return 1;
}
