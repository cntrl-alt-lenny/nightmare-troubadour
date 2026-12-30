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
extern int func_020207e8(void);
extern int ScriptPlayer_GetOption(int index);
extern int func_02021338(void);
extern int func_02021934(void);
extern int func_02023bd0(void);
extern int func_02024a88(void);
extern int func_02025b70(void);
extern int func_0202688c(void);

int func_0201ee14(Script *script) {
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
    if (script->callback) {
        script->callback(script->arg);
    }
    MI_CpuClear32(script, sizeof(Script));
    player->users--;
    if (!player->users) {
        player->state = 0;
        func_020207e8();
        if (!ScriptPlayer_GetOption(1)) {
            func_02021338();
            func_02021934();
            func_02023bd0();
        }
        func_02024a88();
        func_02025b70();
        func_0202688c();
    }
    return 1;
}
