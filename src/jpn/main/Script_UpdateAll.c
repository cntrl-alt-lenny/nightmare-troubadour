#include "../game/script_player.h"
#include "../game/script_objects.h"

extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int ScriptObject_Compare(ScriptObjectState *object, u32 flags, int index, int right);
extern int func_02020134(ScriptObjectState *object);
extern int func_02020d30(ScriptCamera *object);
extern int func_02021660(ScriptLightSet *object);
extern int func_02022ee4(ScriptModel *object);
extern int func_020245fc(ScriptBackground *object);
extern int func_0202547c(ScriptSprite *object);
extern int func_0202639c(ScriptEffect *object);
extern int Script_Start(Script *script);
extern int ScriptPlayer_PauseUpdates(Script *slot);
extern int Script_CountFrame(void);

int Script_UpdateAll(ScriptPlayer *player) {
    ScriptObjectState *object;
    int j;
    ScriptEntry *entry;
    u32 *event;
    u32 word;
    Script *script;
    int i;
    u32 *previousPc;
    int value;

    for (player->current = 0; player->current < SCRIPT_SLOTS; player->current++) {
        script = &player->slots[player->current];
        if (script->commands != 0 && !script->paused) {
            i = 0;
            if (script->count > 0) {
                entry = script->entries;
                do {
                object = entry->object;
                if (script->checkEvents) {
                    for (j = 0; j < SCRIPT_EVENTS; j++) {
                        event = object->events[j];
                        if (event != 0) {
                            word = event[0];
                            value = (short)ScriptObject_ReadOperand(object,
                                (word >> 16) & 0xff, event[1] & 0xffff);
                            if (ScriptObject_Compare(object, (word >> 8) & 0xff,
                                word & 0xff, value)) {
                                object->pc = (u32 *)event[2];
                                for (j = 0; j < SCRIPT_EVENTS; j++) {
                                    object->events[j] = 0;
                                }
                                object->timer = 0;
                            }
                        }
                    }
                }
                switch (entry->type) {
                case 0:
                    previousPc = object->pc;
                    while ((*object->pc >> 24) != 0xf0) {
                        if (func_02020134(object)) {
                            break;
                        }
                    }
                    if (object->pc != previousPc) {
                        object->timer = 0;
                    } else {
                        object->timer++;
                    }
                    break;
                case 1:
                    func_02020d30(entry->object);
                    break;
                case 2:
                    func_02021660(entry->object);
                    break;
                case 3:
                    func_02022ee4(entry->object);
                    break;
                case 4:
                    func_020245fc(entry->object);
                    break;
                case 5:
                    func_0202547c(entry->object);
                    break;
                case 6:
                    func_0202639c(entry->object);
                    break;
                }
                if (script->requests & REQUEST_REPLACED) {
                    break;
                }
                i++;
                entry++;
                } while (i < script->count);
            }
            if (script->requests & REQUEST_CLOSE) {
                func_0201edcc(script);
            } else if (script->requests & REQUEST_START) {
                Script_Start(script);
            } else if (script->requests & REQUEST_PAUSE) {
                ScriptPlayer_PauseUpdates(script);
            }
            script->requests = 0;
        }
    }
    Script_CountFrame();
    return 1;
}
