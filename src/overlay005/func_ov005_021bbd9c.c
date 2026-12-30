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
extern int ScriptObject_GetValueThunk(void *object, int index);

int func_ov005_021bbd9c(UnkStruct *self, int value) {
    int i;
    int divisor;
    void *object;
    int j;
    int exponent;
    UnkEntry *entry = data_ov005_021c0508;

    for (i = 0; i < 14; entry++, i++) {
        if (entry->unk8 >= 2 && entry->unk8 <= 7) {
            object = Script_FindObject(self->script, 5, entry->unk8 + 15);
            exponent = entry->unk8 - 2;
            divisor = 1;
            for (j = 0; j < exponent; j++) {
                divisor *= 10;
            }
            ScriptObject_SetValue(object, 12, 0);
            ScriptObject_SetValue(object, 13, entry->unkc + value / divisor % 10);
            ScriptObject_SetValue(object, 0, ScriptObject_GetValueThunk(object, 0) | 0x40);
        }
    }
    return 1;
}
