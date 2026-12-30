#include <nitro/mi.h>
#include "../game/script_player.h"

extern int func_0201f1c8(void);

int func_0201f0dc(void) {
    func_0201f1c8();
    MI_CpuClear32(&gScriptPlayer, sizeof(gScriptPlayer));
    return 1;
}
