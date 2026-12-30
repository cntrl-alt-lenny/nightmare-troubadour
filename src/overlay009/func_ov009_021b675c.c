#include "game/ov009_shared.h"
#include "game/script_player.h"

extern char data_0206a000[];

extern Script *func_0201f130(void *entry);

int func_ov009_021b675c(Ov009_021b6954 *holder) {
    if (holder->script == 0) {
        holder->script = func_0201f130(data_0206a000);
        Script_Start(holder->script);
    }
    return 1;
}
