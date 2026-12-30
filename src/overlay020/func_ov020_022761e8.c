#include "game/ov020_board.h"
#include "game/script_player.h"

typedef struct {
    void *resource;
    int count;
} Ov020SpriteEffectDefinition;

extern Ov020SpriteEffectDefinition data_ov020_0227f6e8[];

extern Script *func_0201f130(void *entry);
extern void func_ov020_022761d8(void *context);

Script *func_ov020_022761e8(Ov020SpriteEffect *slots, int effectId, int value,
        const Ov020EffectPoint *firstPosition, const Ov020EffectPoint *secondPosition) {
    Ov020SpriteEffectDefinition *def = &data_ov020_0227f6e8[effectId];
    Ov020SpriteEffect *slot;
    int i;
    void *object;
    int n;

    for (n = 0; n < 16; n++) {
        if (slots[n].script == 0) {
            break;
        }
    }
    if (n == 16) {
        return 0;
    }
    slot = &slots[n];
    slots[n].script = func_0201f130(def->resource);
    slot->effectId = effectId;
    Script_Start(slots[n].script);
    Script_SetCloseCallback(slots[n].script, func_ov020_022761d8, slot);
    for (i = 0; i < def->count; i++) {
        object = Script_FindObject(slot->script, 3, i);
        ScriptObject_SetValue(object, 13, value);
        if (firstPosition == 0) {
            ScriptObject_SetValue(object, 3, 0);
            ScriptObject_SetValue(object, 4, 0);
            ScriptObject_SetValue(object, 5, 0);
        } else {
            ScriptObject_SetValue(object, 3, firstPosition->x);
            ScriptObject_SetValue(object, 4, firstPosition->y);
            ScriptObject_SetValue(object, 5, firstPosition->z);
        }
        if (secondPosition == 0) {
            ScriptObject_SetValue(object, 6, 0);
            ScriptObject_SetValue(object, 7, 0);
            ScriptObject_SetValue(object, 8, 0);
        } else {
            ScriptObject_SetValue(object, 6, secondPosition->x);
            ScriptObject_SetValue(object, 7, secondPosition->y);
            ScriptObject_SetValue(object, 8, secondPosition->z);
        }
    }
    return slot->script;
}
