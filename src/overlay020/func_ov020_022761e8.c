typedef struct Script Script;

typedef struct {
    Script *script;
    int effectId;
} Ov020SpriteEffect;

typedef struct {
    void *resource;
    int count;
} Ov020SpriteEffectDefinition;

extern Ov020SpriteEffectDefinition data_ov020_0227f6e8[];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern int Script_SetCloseCallback(Script *script, void (*callback)(), void *arg);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern void func_ov020_022761d8(Ov020SpriteEffect *slot);

Script *func_ov020_022761e8(Ov020SpriteEffect *slots, int effectId, int value,
        const int *firstPosition, const int *secondPosition) {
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
            ScriptObject_SetValue(object, 3, firstPosition[0]);
            ScriptObject_SetValue(object, 4, firstPosition[1]);
            ScriptObject_SetValue(object, 5, firstPosition[2]);
        }
        if (secondPosition == 0) {
            ScriptObject_SetValue(object, 6, 0);
            ScriptObject_SetValue(object, 7, 0);
            ScriptObject_SetValue(object, 8, 0);
        } else {
            ScriptObject_SetValue(object, 6, secondPosition[0]);
            ScriptObject_SetValue(object, 7, secondPosition[1]);
            ScriptObject_SetValue(object, 8, secondPosition[2]);
        }
    }
    return slot->script;
}
