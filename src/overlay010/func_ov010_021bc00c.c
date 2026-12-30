typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x18];
    int unk1c;
    int unk20;
} Unk021bc00c;

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov010_021bc00c(Unk021bc00c *arg0, int arg1) {
    int value;
    void *object = Script_FindObject(arg0->script, 5, 0);

    if (arg0->unk20 >= 0 && arg0->unk20 < 5) {
        value = 0x321;
        ScriptObject_SetValue(object, 3, arg0->unk1c * 0x13 + 7);
        ScriptObject_SetValue(object, 4, arg0->unk20 * 0x1e + 0x22);
        ScriptObject_SetValue(object, 0x11, 1);
        ScriptObject_SetValue(object, 0x12, 0);
        ScriptObject_SetValue(object, 0xc, 0);
        ScriptObject_SetValue(object, 0xd, arg1 ? 1 : 0);
    } else {
        value = 0;
    }
    ScriptObject_SetValue(object, 0, value);
    return 1;
}
