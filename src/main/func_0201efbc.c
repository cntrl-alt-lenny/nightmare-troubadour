#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct ScriptObjectState ScriptObjectState;
typedef struct ScriptCamera ScriptCamera;
typedef struct ScriptModel ScriptModel;
typedef struct ScriptBackground ScriptBackground;
typedef struct ScriptSprite ScriptSprite;
typedef struct ScriptEffect ScriptEffect;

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
extern int func_020208b8(ScriptObjectState *object);
extern int Script_ReleaseCamera(ScriptCamera *camera);
extern int func_02021a4c(ScriptObjectState *object);
extern int func_02023ca8(ScriptModel *model);
extern int func_02024b6c(ScriptBackground *background);
extern int func_02025c00(ScriptSprite *sprite);
extern int Script_ReleaseEffect(ScriptEffect *effect);
extern int func_02020990(void);
extern int ScriptPlayer_GetOption(int index);
extern int func_020214e0(void);
extern int func_02021adc(void);
extern int func_02023d78(void);
extern int func_02024c30(void);
extern int func_02025d18(void);
extern int func_02026a34(void);

int func_0201efbc(Script *script) {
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
            func_020208b8(entry->object);
            break;
        case 1:
            Script_ReleaseCamera(entry->object);
            break;
        case 2:
            func_02021a4c(entry->object);
            break;
        case 3:
            func_02023ca8(entry->object);
            break;
        case 4:
            func_02024b6c(entry->object);
            break;
        case 5:
            func_02025c00(entry->object);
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
        func_02020990();
        if (!ScriptPlayer_GetOption(1)) {
            func_020214e0();
            func_02021adc();
            func_02023d78();
        }
        func_02024c30();
        func_02025d18();
        func_02026a34();
    }
    return 1;
}
