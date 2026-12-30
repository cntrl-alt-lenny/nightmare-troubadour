#include <nitro/mi.h>
#include "../game/script_player.h"

extern int func_0201f210(void);

int func_0201f124(void) {
    func_0201f210();
    MI_CpuClear32(&gScriptPlayer, sizeof(gScriptPlayer));
    return 1;
}
