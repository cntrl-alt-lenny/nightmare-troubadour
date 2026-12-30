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

extern UnkEntry data_ov005_021c0508[];
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov005_021bbca0(UnkStruct *self) {
    int i;
    UnkEntry *entry = data_ov005_021c0508;
    void *object;

    for (i = 0; i < 14; i++, entry++) {
        if (entry->unk8 >= 0) {
            object = Script_FindObject(self->script, 5, entry->unk8 + 15);
            ScriptObject_SetValue(object, 3, entry->unk0);
            ScriptObject_SetValue(object, 4, entry->unk2);
            ScriptObject_SetValue(object, 15, entry->unk4);
            ScriptObject_SetValue(object, 16, entry->unk6);
            ScriptObject_SetValue(object, 12, 0);
            ScriptObject_SetValue(object, 13, entry->unkc);
            ScriptObject_SetValue(object, 0, 0x71);
        }
    }
    return 1;
}
