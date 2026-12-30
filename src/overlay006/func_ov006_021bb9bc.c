typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x20];
    int unk24;
    int unk28;
    int unk2C;
} UnkStruct;

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov006_021bb9bc(UnkStruct *self) {
    int row = self->unk24 == 0 ? self->unk28 : self->unk2C;
    void *object = Script_FindObject(self->script, 4, 2);
    int value;

    if (row >= 0 && row < 8) {
        value = 0x21;
        ScriptObject_SetValue(object, 3, 0xb);
        ScriptObject_SetValue(object, 4, row * 16 + 0x30);
    } else {
        value = 0;
    }
    ScriptObject_SetValue(object, 0, value);
    return 1;
}
