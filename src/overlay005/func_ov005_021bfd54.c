typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x1c];
    int unk20;
    char pad24[0x48];
    int unk6c;
} UnkStruct;

extern void func_ov005_021bfbec(UnkStruct *self);
extern void func_ov005_021bfae4(UnkStruct *self);
extern void func_ov005_021bf8ac(UnkStruct *self);
extern void func_ov005_021bf9ac(UnkStruct *self, int arg1);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov005_021bfd54(UnkStruct *self, int arg1, int arg2) {
    void *object;

    if (self->unk20 != arg1 || arg2 != 0) {
        self->unk20 = arg1;
        func_ov005_021bfbec(self);
        func_ov005_021bfae4(self);
        func_ov005_021bf8ac(self);
        if (self->unk6c != 0) {
            func_ov005_021bf9ac(self, 0);
        }
    }
    if (self->script == 0) {
        return 1;
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 3, 1), 0, 1);
    object = Script_FindObject(self->script, 3, 2);
    ScriptObject_SetValue(object, 2, 0x19);
    ScriptObject_SetValue(object, 0, 0x81);
    return 1;
}
