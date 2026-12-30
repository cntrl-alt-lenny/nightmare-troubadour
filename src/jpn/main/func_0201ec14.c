#include <nitro/mi.h>
#include "../game/script_player.h"

typedef struct ScriptObjectState ScriptObjectState;
typedef struct ScriptCamera ScriptCamera;
typedef struct ScriptModel ScriptModel;
typedef struct ScriptBackground ScriptBackground;
typedef struct ScriptSprite ScriptSprite;
typedef struct ScriptEffect ScriptEffect;
extern int func_020206c8(ScriptObjectState *object);
extern int Script_ReleaseCamera(ScriptCamera *camera);
extern int func_0202185c(ScriptObjectState *object);
extern int func_02023ab8(ScriptModel *model);
extern int func_0202497c(ScriptBackground *background);
extern int func_02025a10(ScriptSprite *sprite);
extern int Script_ReleaseEffect(ScriptEffect *effect);
extern int func_0201e694(Script *script, const u32 *list);

int func_0201ec14(Script *script, const u32 *commands) {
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
            func_020206c8(entry->object);
            break;
        case 1:
            Script_ReleaseCamera(entry->object);
            break;
        case 2:
            func_0202185c(entry->object);
            break;
        case 3:
            func_02023ab8(entry->object);
            break;
        case 4:
            func_0202497c(entry->object);
            break;
        case 5:
            func_02025a10(entry->object);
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
            script->count = func_0201e694(script, command);
            break;
        }
    }
    script->requests |= 8;
    return 1;
}
