typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[8];
    char unkc[5][0x20];
    int unkac;
} Unk021beb4c;

typedef struct {
    char pad0[4];
    u32 language : 3;
} Struct_02096fa8;

extern char data_0208dbe0[];
extern Struct_02096fa8 data_02096fa8;
extern int data_ov005_021c0730[];
extern int data_ov005_021c0748[];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_020202b8(int index, char *text);
extern int func_ov005_021beb4c(Unk021beb4c *arg0, int show);
extern int func_ov005_021bea54(Unk021beb4c *arg0);

int func_ov005_021bed7c(Unk021beb4c *arg0) {
    int language;
    int i;
    void *object;

    if (arg0->script == 0) {
        arg0->script = func_0201f130(data_0208dbe0);
        Script_Start(arg0->script);
    }
    language = data_02096fa8.language;
    ScriptObject_SetValue(Script_FindObject(arg0->script, 5, 1), 0, 1);
    for (i = 0; i < 5; i++) {
        object = Script_FindObject(arg0->script, 5, i + 2);
        ScriptObject_SetValue(object, 2, i + 0x20);
        ScriptObject_SetValue(object, 3, 0x10);
        ScriptObject_SetValue(object, 4, i * 0x18 + 0x27);
        ScriptObject_SetValue(object, 15, 0);
        ScriptObject_SetValue(object, 16, 1);
        ScriptObject_SetValue(object, 0, 0xb0);
    }
    for (i = 0; i < 5; i++) {
        object = Script_FindObject(arg0->script, 5, i + 7);
        ScriptObject_SetValue(object, 2, i);
        ScriptObject_SetValue(object, 3, data_ov005_021c0748[language] + 0x20);
        ScriptObject_SetValue(object, 4, i * 0x18 + 0x1b);
        ScriptObject_SetValue(object, 15, 0);
        ScriptObject_SetValue(object, 16, 1);
        ScriptObject_SetValue(object, 12, data_ov005_021c0730[language]);
        ScriptObject_SetValue(object, 13, 0);
        ScriptObject_SetValue(object, 0, 0x70);
    }
    for (i = 0; i < 5; i++) {
        char *text = arg0->unkc[i];

        text[0] = 0;
        func_020202b8(i + 0x20, text);
    }
    func_ov005_021beb4c(arg0, 1);
    func_ov005_021bea54(arg0);
    return 1;
}
