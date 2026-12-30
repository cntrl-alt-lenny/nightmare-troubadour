#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct ScriptEntry {
    int type;
    void *object;
    u32 unk8;
} ScriptEntry;

typedef struct Script {
    int unk0;
    const u32 *commands;
    int requests;
    void (*callback)(void *arg);
    void *arg;
    int count;
    ScriptEntry entries[0x80];
} Script;

typedef struct ScriptPlayer {
    int state;
    int current;
    int users;
    int options[2];
    Script slots[];
} ScriptPlayer;

extern ScriptPlayer gScriptPlayer;
extern int func_02020998(void);
extern int ScriptPlayer_GetOption(int index);
extern int func_0202150c(void);
extern int func_02021ae4(void);
extern int func_02023d80(void);
extern int func_02024c38(void);
extern int func_02025d70(void);
extern int func_02026a50(void);
extern int func_0201e884(Script *script, const u32 *list);

Script *func_0201f130(const u32 *script) {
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
        func_02020998();
        if (ScriptPlayer_GetOption(1) == 0) {
            func_0202150c();
            func_02021ae4();
            func_02023d80();
        }
        func_02024c38();
        func_02025d70();
        func_02026a50();
    }
    for (;;) {
        if ((*script >> 24) == 0) {
            return 0;
        }
        if ((*script >> 24) == 0xf1) {
            slot->count = func_0201e884(slot, script);
            break;
        }
        script++;
    }
    player->users++;
    return slot;
}
