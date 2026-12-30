#include "../game/script_objects.h"

extern void G3d_ResetDrawingState(void);
extern int func_02020a60(ScriptCamera *camera);
extern int func_020215c8(ScriptLightSet *set);
extern int func_02022d58(ScriptModel *model);
extern int func_02024474(ScriptBackground *background);
extern int func_0202542c(ScriptSprite *sprite);
extern int Script_ApplyEffect(ScriptEffect *effect);
extern int Script_SendSpriteLists(void);
extern int func_0202077c(void);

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
                    func_02020a60(entry->object);
                    break;
                case 2:
                    func_020215c8(entry->object);
                    break;
                case 3:
                    func_02022d58(entry->object);
                    break;
                case 4:
                    func_02024474(entry->object);
                    break;
                case 5:
                    func_0202542c(entry->object);
                    break;
                case 6:
                    Script_ApplyEffect(entry->object);
                    break;
                }
            }
        }
    }
    Script_SendSpriteLists();
    func_0202077c();
    return 1;
}
