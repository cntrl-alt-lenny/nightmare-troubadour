typedef short s16;
typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    s16 unk0;
    s16 unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Entry_021be730;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct {
    Script *script;
} Unk021bccfc;

extern char data_020911a0[];
extern Struct_02096fa8 data_02096fa8;
extern int data_ov004_021be4e0[];
extern Entry_021be730 data_ov004_021be730[][5];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov004_021bccfc(Unk021bccfc *self) {
    int language;
    void *object;
    int i;
    int j;

    self->script = func_0201f130(data_020911a0);
    Script_Start(self->script);
    language = data_02096fa8.language;
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    object = Script_FindObject(self->script, 5, 0);
    ScriptObject_SetValue(object, 3, 200);
    ScriptObject_SetValue(object, 4, 128);
    ScriptObject_SetValue(object, 12, data_ov004_021be4e0[language]);
    ScriptObject_SetValue(object, 0, 7);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            if (data_ov004_021be730[i][j].unk4 >= 0) {
                object = Script_FindObject(self->script, 5, data_ov004_021be730[i][j].unk4 + 2);
                ScriptObject_SetValue(object, 3, data_ov004_021be730[i][j].unk0);
                ScriptObject_SetValue(object, 4, data_ov004_021be730[i][j].unk2 + 1);
                ScriptObject_SetValue(object, 12,
                    data_ov004_021be730[i][j].unk10 == 10 ? 13 : data_ov004_021be730[i][j].unk8);
                ScriptObject_SetValue(object, 0, 7);
            }
        }
    }
    return 1;
}
