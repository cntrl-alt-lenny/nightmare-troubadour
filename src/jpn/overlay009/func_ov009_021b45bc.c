#include "../game/ov009_shared.h"
#include "../game/script_player.h"

extern const u32 data_02069360[];

int func_ov009_021b45bc(Ov009_021b6954 *holder) {
    if (holder->script == 0) {
        holder->script = func_0201ef40(data_02069360);
        Script_Start(holder->script);
    }
    return 1;
}
