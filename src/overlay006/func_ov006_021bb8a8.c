typedef struct Script Script;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} UnkEntry;

typedef struct {
    Script *script;
} UnkStruct;

extern UnkEntry data_ov006_021bf234[];
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov006_021bb8a8(UnkStruct *self) {
    int i;
    UnkEntry *entry = data_ov006_021bf234;
    void *object;

    for (i = 0; i < 5; entry++, i++) {
        if (entry->unk8 >= 0) {
            object = Script_FindObject(self->script, 5, entry->unk8 + 24);
            ScriptObject_SetValue(object, 2, i);
            ScriptObject_SetValue(object, 3, entry->unk0);
            ScriptObject_SetValue(object, 4, entry->unk2);
            ScriptObject_SetValue(object, 15, entry->unk4);
            ScriptObject_SetValue(object, 16, entry->unk6);
            ScriptObject_SetValue(object, 12, 0);
            ScriptObject_SetValue(object, 13, entry->unkc);
            ScriptObject_SetValue(object, 0, 0xe1);
        }
    }
    return 1;
}
