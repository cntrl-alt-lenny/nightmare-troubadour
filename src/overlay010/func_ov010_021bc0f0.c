typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x10];
    int unk14;
} Struct_ov010_021bc0f0;

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov010_021bc0f0(Struct_ov010_021bc0f0 *self) {
    void *object = Script_FindObject(self->script, 4, 3);
    int value;

    if (self->unk14 >= 0 && self->unk14 < 6) {
        value = 0x21;
        ScriptObject_SetValue(object, 3, 0x11);
        ScriptObject_SetValue(object, 4, self->unk14 * 20 + 0x37);
    } else {
        value = 0;
    }
    ScriptObject_SetValue(object, 0, value);
    return 1;
}
