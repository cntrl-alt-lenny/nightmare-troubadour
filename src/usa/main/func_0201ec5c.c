#include <nitro/mi.h>
#include "../game/script_player.h"

typedef struct ScriptObjectState ScriptObjectState;
typedef struct ScriptCamera ScriptCamera;
typedef struct ScriptModel ScriptModel;
typedef struct ScriptBackground ScriptBackground;
typedef struct ScriptSprite ScriptSprite;
typedef struct ScriptEffect ScriptEffect;
extern int func_02020710(ScriptObjectState *object);
extern int Script_ReleaseCamera(ScriptCamera *camera);
extern int func_020218a4(ScriptObjectState *object);
extern int func_02023b00(ScriptModel *model);
extern int func_020249c4(ScriptBackground *background);
extern int func_02025a58(ScriptSprite *sprite);
extern int Script_ReleaseEffect(ScriptEffect *effect);
extern int func_0201e6dc(Script *script, const u32 *list);

int func_0201ec5c(Script *script, const u32 *commands) {
    int i;
    ScriptEntry *entry;
    const u32 *command;
    ScriptPlayer *player = &gScriptPlayer;

    if (!script) {
        script = &player->slots[player->current];
    }
    for (i = 0; i < script->count; i++) {
        entry = &script->entries[i];
        switch (entry->type) {
        case 0:
            func_02020710(entry->object);
            break;
        case 1:
            Script_ReleaseCamera(entry->object);
            break;
        case 2:
            func_020218a4(entry->object);
            break;
        case 3:
            func_02023b00(entry->object);
            break;
        case 4:
            func_020249c4(entry->object);
            break;
        case 5:
            func_02025a58(entry->object);
            break;
        case 6:
            Script_ReleaseEffect(entry->object);
            break;
        }
    }
    MI_CpuClear32(script, sizeof(Script));
    script->commands = commands;
    command = script->commands;
    for (;; command++) {
        u32 kind = *command >> 24;
        if (!kind) {
            return 0;
        }
        if (kind == 0xf1) {
            script->count = func_0201e6dc(script, command);
            break;
        }
    }
    script->requests |= 8;
    return 1;
}
