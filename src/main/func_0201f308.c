#include "game/memory_clear.h"
#include "game/script_player.h"

int func_0201f308(void) {
    MI_CpuClear32(&gScriptPlayer, sizeof(gScriptPlayer));
    return 1;
}
