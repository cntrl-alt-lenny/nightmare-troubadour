#include "game/script_player.h"
#include "game/ov005_shared.h"

int func_ov005_021bf824(Script **handle) {
    if (*handle != 0) {
        func_0201efbc(*handle);
        *handle = 0;
    }
    return 1;
}
