typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    Script *script;
} ScriptHolder;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern char data_0208c6f0[];
extern Struct_02096fa8 data_02096fa8;

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern void func_020202fc(int, int);

int func_ov008_021b6b60(ScriptHolder *holder) {
    int i;

    holder->script = func_0201f130(data_0208c6f0);
    Script_Start(holder->script);
    for (i = 0; i < 6; i++) {
        ScriptObject_SetValue(Script_FindObject(holder->script, 4, i), 0, 1);
    }
    func_020202fc(2, data_02096fa8.unk4_0);
    return 1;
}
