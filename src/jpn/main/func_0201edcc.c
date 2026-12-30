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
extern int func_020207a0(void);
extern int ScriptPlayer_GetOption(int index);
extern int func_020212f0(void);
extern int func_020218ec(void);
extern int func_02023b88(void);
extern int func_02024a40(void);
extern int func_02025b28(void);
extern int func_02026844(void);

int func_0201edcc(Script *script) {
    ScriptPlayer *player = &gScriptPlayer;
    int i;
    ScriptEntry *entry;

    if (!player->state) {
        return 1;
    }
    if (!script->commands) {
        return 0;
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
    if (script->callback) {
        script->callback(script->arg);
    }
    MI_CpuClear32(script, sizeof(Script));
    player->users--;
    if (!player->users) {
        player->state = 0;
        func_020207a0();
        if (!ScriptPlayer_GetOption(1)) {
            func_020212f0();
            func_020218ec();
            func_02023b88();
        }
        func_02024a40();
        func_02025b28();
        func_02026844();
    }
    return 1;
}
