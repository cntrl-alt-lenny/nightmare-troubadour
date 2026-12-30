typedef struct Script Script;

typedef struct {
    char pad0[0x1c];
    int unk1c;
} Unk021b7a04;

typedef struct {
    Script *script;
    char pad4[0x1b0];
    int unk1b4[12];
    int unk1e4;
    int unk1e8;
    char pad1ec[8];
    int unk1f4;
} UnkStruct;

extern Unk021b7a04 data_ov005_021c0ef4;
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov005_021bfd48(Unk021b7a04 *self, int value);
extern int func_ov005_021bbed0(UnkStruct *self, int arg1);

int func_ov005_021bc688(UnkStruct *self) {
    int i;
    int value;

    self->unk1e4 = 0;
    self->unk1e8 = 0;
    for (i = 0; i < 10; i++) {
        value = 0;
        if (self->unk1f4 & (1 << i)) {
            value = 9;
        }
        ScriptObject_SetValue(Script_FindObject(self->script, 5, i + 5), 0, value);
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 15), 0, 0);
    func_ov005_021bfd48(&data_ov005_021c0ef4, self->unk1b4[self->unk1e4]);
    func_ov005_021bbed0(self, 0);
    return 1;
}
