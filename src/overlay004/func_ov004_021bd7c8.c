typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[8];
    int unkC;
} Unk021bd990;

extern char data_02091c70[];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov004_021bd990(Unk021bd990 *self, int index);

int func_ov004_021bd7c8(Unk021bd990 *self) {
    int i;
    void *object;

    self->script = func_0201f130(data_02091c70);
    Script_Start(self->script);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 1), 0, 1);
    for (i = 0; i < 8; i++) {
        object = Script_FindObject(self->script, 5, i + 2);
        ScriptObject_SetValue(object, 2, i);
        ScriptObject_SetValue(object, 3, i * 0x1b + 0x15);
        ScriptObject_SetValue(object, 4, 0x68);
        ScriptObject_SetValue(object, 0, 1);
    }
    for (i = 0; i < 8; i++) {
        object = Script_FindObject(self->script, 5, i + 10);
        ScriptObject_SetValue(object, 2, i);
        ScriptObject_SetValue(object, 3, i * 0x1b + 0x16);
        ScriptObject_SetValue(object, 4, 0x76);
        ScriptObject_SetValue(object, 0, 1);
    }
    func_ov004_021bd990(self, self->unkC);
    return 1;
}
