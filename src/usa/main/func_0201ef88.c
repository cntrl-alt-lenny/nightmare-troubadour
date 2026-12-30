#include <nitro/mi.h>
#include "../game/script_player.h"

extern int func_020207f0(void);
extern int ScriptPlayer_GetOption(int index);
extern int func_02021364(void);
extern int func_0202193c(void);
extern int func_02023bd8(void);
extern int func_02024a90(void);
extern int func_02025bc8(void);
extern int func_020268a8(void);
extern int func_0201e6dc(Script *script, const u32 *list);

Script *func_0201ef88(const u32 *script) {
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
        func_020207f0();
        if (ScriptPlayer_GetOption(1) == 0) {
            func_02021364();
            func_0202193c();
            func_02023bd8();
        }
        func_02024a90();
        func_02025bc8();
        func_020268a8();
    }
    for (;;) {
        if ((*script >> 24) == 0) {
            return 0;
        }
        if ((*script >> 24) == 0xf1) {
            slot->count = func_0201e6dc(slot, script);
            break;
        }
        script++;
    }
    player->users++;
    return slot;
}
