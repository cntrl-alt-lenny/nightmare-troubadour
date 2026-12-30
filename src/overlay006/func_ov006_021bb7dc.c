typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x20];
    int unk24;
    char pad28[8];
    int unk30;
    int unk34;
    char pad38[0x14];
    int unk4C;
    char pad50[0x20];
    int unk70;
} UnkStruct;

typedef struct {
    char pad0[8];
    int unk8;
    int unkC;
} UnkEntry;

extern UnkEntry data_ov006_021bf234[];

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov006_021bb7dc(UnkStruct *self) {
    int value;
    void *object;
    int i;
    UnkEntry *entry = data_ov006_021bf234;

    for (i = 0; i < 5; i++, entry++) {
        if (entry->unk8 >= 2) {
            value = self->unk4C != 0 ? 0xe1 : 0;
            object = Script_FindObject(self->script, 5, entry->unk8 + 0x18);

            if (entry->unk8 == 4) {
                ScriptObject_SetValue(object, 4,
                    (self->unk24 == 0 ? self->unk30 : self->unk34) * 0x57 / (self->unk70 - 9) + 0x38);
            }
            ScriptObject_SetValue(object, 0, value);
        }
    }
    return 1;
}
