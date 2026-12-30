typedef struct Script Script;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Unk021bfb20;

typedef struct {
    Script *script;
    char pad4[0x14];
    int unk18;
    char pad1c[0x24];
    int unk40;
    char pad44[8];
    int unk4c;
} Unk021bbeb0;

extern Unk021bfb20 data_ov010_021bfb20[];
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov010_021bbeb0(Unk021bbeb0 *arg0) {
    void *object;
    int value;
    int i;
    Unk021bfb20 *entry = data_ov010_021bfb20;

    for (i = 0; i < 7; entry++, i++) {
        if (entry->unk8 >= 0) {
            if (entry->unk8 >= 4 && arg0->unk40 == 0) {
                value = 0;
            } else {
                value = 0x321;
            }
            object = Script_FindObject(arg0->script, 5, entry->unk8 + 2);
            ScriptObject_SetValue(object, 2, entry->unk8);
            ScriptObject_SetValue(object, 3, entry->unk0);
            ScriptObject_SetValue(object, 4, entry->unk8 == 6 ? arg0->unk18 * 0x54 / (arg0->unk4c - 6) + 0x3a : entry->unk2);
            ScriptObject_SetValue(object, 0x11, entry->unk4);
            ScriptObject_SetValue(object, 0x12, entry->unk6);
            ScriptObject_SetValue(object, 0xc, 0);
            ScriptObject_SetValue(object, 0xd, entry->unkc);
            ScriptObject_SetValue(object, 0, value);
        }
    }
    return 1;
}
