typedef short s16;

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
    Script *script;
    char pad4[0x10];
    int unk14;
    int unk18;
} Unk021bc284;

extern Entry_021be730 data_ov004_021be730[][5];

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov004_021bc284(Unk021bc284 *self) {
    Entry_021be730 *entry = &data_ov004_021be730[self->unk18][self->unk14];
    void *object;

    object = Script_FindObject(self->script, 5, 1);
    ScriptObject_SetValue(object, 3, entry->unk0 - 3);
    ScriptObject_SetValue(object, 4, entry->unk2 - 1);
    ScriptObject_SetValue(object, 12, entry->unkC);
    ScriptObject_SetValue(object, 0, 7);
    object = Script_FindObject(self->script, 5, entry->unk4 + 2);
    ScriptObject_SetValue(object, 3, entry->unk0);
    ScriptObject_SetValue(object, 4, entry->unk2 + 1);
    ScriptObject_SetValue(object, 12, 13);
    ScriptObject_SetValue(object, 0, 7);
    return 1;
}
