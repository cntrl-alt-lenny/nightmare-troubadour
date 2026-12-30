#include "../game/script_player.h"
#include "../game/ov003_shared.h"

extern int func_ov003_021b6ef4(void *unused);

int func_ov005_021bbe34(void **handle) {
    if (*handle != 0) {
        func_0201ee14(*handle);
        *handle = 0;
    }
    func_ov003_021b6ef4(&data_ov003_021b92d8);
    return 1;
}
