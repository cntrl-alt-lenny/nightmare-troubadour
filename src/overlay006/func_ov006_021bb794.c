typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x20];
    int unk24;
} UnkStruct;

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov006_021bb794(UnkStruct *self) {
    void *object = Script_FindObject(self->script, 4, 1);

    ScriptObject_SetValue(object, 0xe, self->unk24);
    ScriptObject_SetValue(object, 0, 0x101);
    return 1;
}
