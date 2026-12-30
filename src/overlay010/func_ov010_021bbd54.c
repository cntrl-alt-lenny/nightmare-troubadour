typedef struct Script Script;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Unk021bfa88;

typedef struct {
    Script *script;
    char pad4[0x20];
    int unk24;
    char pad28[0x1c];
    int unk44;
    char pad48[0x270];
    int unk2b8;
} Unk021bb7cc;

extern Unk021bfa88 data_ov010_021bfa88[];
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov010_021bbd54(Unk021bb7cc *arg0) {
    void *object;
    int value;
    int i;
    Unk021bfa88 *entry = data_ov010_021bfa88;

    for (i = 0; i < 4; entry++, i++) {
        if (entry->unk8 >= 0) {
            if (entry->unk8 >= 4 && arg0->unk44 == 0) {
                value = 0;
            } else {
                value = 0x321;
            }
            object = Script_FindObject(arg0->script, 5, entry->unk8 + 2);
            ScriptObject_SetValue(object, 2, entry->unk8);
            ScriptObject_SetValue(object, 3, entry->unk0);
            ScriptObject_SetValue(object, 4, entry->unk8 == 6 ? arg0->unk24 * 0x67 / (arg0->unk2b8 - 5) + 0x2c : entry->unk2);
            ScriptObject_SetValue(object, 0x11, entry->unk4);
            ScriptObject_SetValue(object, 0x12, entry->unk6);
            ScriptObject_SetValue(object, 0xc, 0);
            ScriptObject_SetValue(object, 0xd, entry->unkc);
            ScriptObject_SetValue(object, 0, value);
        }
    }
    return 1;
}
