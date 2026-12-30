#include <nitro/mi.h>
#include "../game/script_player.h"

extern int func_020207a8(void);
extern int ScriptPlayer_GetOption(int index);
extern int func_0202131c(void);
extern int func_020218f4(void);
extern int func_02023b90(void);
extern int func_02024a48(void);
extern int func_02025b80(void);
extern int func_02026860(void);
extern int func_0201e694(Script *script, const u32 *list);

Script *func_0201ef40(const u32 *script) {
    ScriptPlayer *player = &gScriptPlayer;
    Script *slot;
    int i = 0;

    for (;;) {
        if (!player->slots[i].commands) {
            break;
        }
        if (++i >= 8) {
            break;
        }
    }
    slot = &player->slots[i];
    MI_CpuClear32(slot, sizeof(*slot));
    slot->commands = script;
    script = slot->commands;
    if (player->users == 0) {
        func_020207a8();
        if (ScriptPlayer_GetOption(1) == 0) {
            func_0202131c();
            func_020218f4();
            func_02023b90();
        }
        func_02024a48();
        func_02025b80();
        func_02026860();
    }
    for (;;) {
        if ((*script >> 24) == 0) {
            return 0;
        }
        if ((*script >> 24) == 0xf1) {
            slot->count = func_0201e694(slot, script);
            break;
        }
        script++;
    }
    player->users++;
    return slot;
}
