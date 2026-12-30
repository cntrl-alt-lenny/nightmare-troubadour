typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x50];
    int unk54;
} UnkStruct;

extern void *Script_FindObject(Script *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern void func_ov006_021be79c(UnkStruct *self);

int func_ov006_021bed94(UnkStruct *self, int arg1) {
    self->unk54 = arg1;
    if (self->script == 0) {
        return 0;
    }
    func_ov006_021be79c(self);
    if (self->unk54 != 0) {
        void *object = Script_FindObject(self->script, 5, 1);
        int flags = ScriptObject_GetValueThunk(object, 0) | 0x80;

        ScriptObject_SetValue(object, 0, flags);
    }
    return 1;
}
