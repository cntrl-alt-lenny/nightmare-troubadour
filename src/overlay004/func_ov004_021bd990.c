typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[8];
    int unkC;
} Unk021bd990;

extern void *Script_FindObject(Script *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov004_021bd990(Unk021bd990 *self, int index) {
    void *object;
    int flags;

    self->unkC = index;
    object = Script_FindObject(self->script, 5, 0);
    flags = ScriptObject_GetValueThunk(object, 0) | 2;
    ScriptObject_SetValue(object, 3, self->unkC * 0x1b + 0x26);
    ScriptObject_SetValue(object, 4, 0x84);
    ScriptObject_SetValue(object, 0, flags);
    return 1;
}
