#include "../game/script_player.h"
#include "../game/ov003_shared.h"

extern int func_ov003_021b6d48(void *unused);

int func_ov005_021bbc54(void **handle) {
    if (*handle != 0) {
        func_0201edcc(*handle);
        *handle = 0;
    }
    func_ov003_021b6d48(&data_ov003_021b90f8);
    return 1;
}
