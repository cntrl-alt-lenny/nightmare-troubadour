typedef struct ScriptLightSet ScriptLightSet;
typedef struct ScriptSprite ScriptSprite;
typedef struct ScriptEffect ScriptEffect;

typedef struct {
    int type;
    void *object;
    int unk8;
} ScriptEntry;

typedef struct {
    unsigned int paused : 1;
    void *commands;
    int pad8[3];
    int count;
    ScriptEntry entries[128];
} Script;

typedef struct {
    int unk0;
    int current;
    int pad8[3];
    Script slots[8];
} ScriptPlayer;

extern void G3d_ResetDrawingState(void);
extern int func_02020c50(void *camera);
extern int func_020217b8(ScriptLightSet *set);
extern int func_02022f48(void *model);
extern int func_02024664(void *background);
extern int func_0202561c(ScriptSprite *sprite);
extern int Script_ApplyEffect(ScriptEffect *effect);
extern int Script_SendSpriteLists(void);
extern int func_0202096c(void);

int Script_DrawAll(ScriptPlayer *player) {
    int i;
    Script *script;
    ScriptEntry *entry;

    G3d_ResetDrawingState();
    for (player->current = 0; player->current < 8; player->current++) {
        script = &player->slots[player->current];
        if (script->commands != 0 && !script->paused) {
            for (i = 0; i < script->count; i++) {
                entry = &script->entries[i];
                switch (entry->type) {
                case 0:
                    break;
                case 1:
                    func_02020c50(entry->object);
                    break;
                case 2:
                    func_020217b8(entry->object);
                    break;
                case 3:
                    func_02022f48(entry->object);
                    break;
                case 4:
                    func_02024664(entry->object);
                    break;
                case 5:
                    func_0202561c(entry->object);
                    break;
                case 6:
                    Script_ApplyEffect(entry->object);
                    break;
                }
            }
        }
    }
    Script_SendSpriteLists();
    func_0202096c();
    return 1;
}
