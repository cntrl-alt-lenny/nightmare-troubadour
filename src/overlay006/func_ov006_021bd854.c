typedef struct Script Script;

typedef struct {
    Script *script;
} UnkStruct;

extern void *Script_FindObject(Script *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov006_021bd854(UnkStruct *self) {
    void *object = Script_FindObject(self->script, 5, 0x18);
    int flags = ScriptObject_GetValueThunk(object, 0) | 0x80;

    ScriptObject_SetValue(object, 0xc, 0);
    ScriptObject_SetValue(object, 0xd, 0x22);
    ScriptObject_SetValue(object, 0, flags);
    return 1;
}
