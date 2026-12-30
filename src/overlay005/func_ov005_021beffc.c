typedef struct Script Script;

typedef struct {
    Script *script;
} ScriptHolder;

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov005_021beffc(ScriptHolder *holder, int row) {
    void *object = Script_FindObject(holder->script, 5, 0);

    ScriptObject_SetValue(object, 3, 0x10);
    ScriptObject_SetValue(object, 4, row * 0x18 + 0x27);
    ScriptObject_SetValue(object, 0xf, 0);
    ScriptObject_SetValue(object, 0x10, 0);
    ScriptObject_SetValue(object, 0, 0x31);
    return 1;
}
