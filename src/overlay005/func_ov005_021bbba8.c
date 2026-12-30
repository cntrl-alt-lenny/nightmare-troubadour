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
    char pad4[0x1a0];
    int unk1a4;
    char pad1a8[0x44];
    int unk1ec;
    char pad1f0[0x18];
    int unk208;
} UnkStruct;

extern UnkEntry data_ov005_021c0508[];
extern int Script_GetSharedValue(int index);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov005_021bbba8(UnkStruct *self) {
    void *object;
    int i;
    UnkEntry *entry = data_ov005_021c0508;

    for (i = 0; i < 14; i++, entry++) {
        if (entry->unk8 >= 10) {
            if (self->unk208 == 0 || (Script_GetSharedValue(0) & 1)) {
                ScriptObject_SetValue(Script_FindObject(self->script, 5, entry->unk8 + 15), 0, 0);
            } else {
                object = Script_FindObject(self->script, 5, entry->unk8 + 15);
                if (entry->unk8 == 13) {
                    ScriptObject_SetValue(object, 3, self->unk1ec * 168 / (self->unk1a4 - 5) + 22);
                }
                ScriptObject_SetValue(object, 0, 0x71);
            }
        }
    }
    return 1;
}
