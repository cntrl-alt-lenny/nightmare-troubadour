#include "../game/script_player.h"
#include "../game/ov005_shared.h"

int func_ov005_021bd528(Script **handle) {
    if (*handle != 0) {
        func_0201edcc(*handle);
        *handle = 0;
    }
    return 1;
}
