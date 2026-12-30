typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

typedef struct {
    Script *script;
} Unk021bc170;

extern Struct_02096fa8 data_02096fa8;
extern int data_ov010_021bfa20[];
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov010_021bc170(Unk021bc170 *arg0) {
    void *object;
    int value;
    int language = data_02096fa8.language;

    object = Script_FindObject(arg0->script, 5, 1);
    if (data_ov010_021bfa20[language] >= 0) {
        value = 0x321;
        ScriptObject_SetValue(object, 3, 0);
        ScriptObject_SetValue(object, 4, 0);
        ScriptObject_SetValue(object, 0x11, 2);
        ScriptObject_SetValue(object, 0x12, 0);
        ScriptObject_SetValue(object, 0xc, data_ov010_021bfa20[language]);
        ScriptObject_SetValue(object, 0xd, 0);
    } else {
        value = 0;
    }
    ScriptObject_SetValue(object, 0, value);
    return 1;
}
