typedef struct Script Script;

typedef struct {
    Script *script;
} ScriptHolder;

extern char data_0208c170[];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov003_021b9674(ScriptHolder *holder) {
    holder->script = func_0201f130(data_0208c170);
    Script_Start(holder->script);
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 1), 0, 1);
    ScriptObject_SetValue(Script_FindObject(holder->script, 5, 0), 0, 1);
    return 1;
}
