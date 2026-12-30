#include "game/memory_clear.h"
#include "game/script_player.h"

extern int func_0201f3b8(void);

int func_0201f2cc(void) {
    func_0201f3b8();
    MI_CpuClear32(&gScriptPlayer, sizeof(gScriptPlayer));
    return 1;
}
