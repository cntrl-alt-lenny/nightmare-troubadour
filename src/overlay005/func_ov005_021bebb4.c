typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0xa8];
    int unkac;
} Unk021beb4c;

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov005_021beb4c(Unk021beb4c *arg0, int show);

int func_ov005_021bebb4(Unk021beb4c *arg0) {
    int i;

    ScriptObject_SetValue(Script_FindObject(arg0->script, 5, 0), 0, 0);
    for (i = 0; i < 5; i++) {
        ScriptObject_SetValue(Script_FindObject(arg0->script, 5, i + 2), 0, 0);
    }
    for (i = 0; i < 5; i++) {
        ScriptObject_SetValue(Script_FindObject(arg0->script, 5, i + 7), 0, 0);
    }
    func_ov005_021beb4c(arg0, 0);
    return 1;
}
