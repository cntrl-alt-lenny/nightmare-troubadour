typedef struct Script Script;

typedef struct {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Unk021be8c0;

typedef struct {
    Script *script;
    char pad4[0x10];
    int unk14;
    int unk18;
    char pad1C[0x18];
    int unk34;
    char pad38[0x24];
    int unk5C;
    int unk60;
    int unk64;
} Unk021bb7d0;

extern Unk021be8c0 data_ov004_021be8c0[][5];

extern int func_ov004_021bc284(Unk021bb7d0 *self);
extern int func_ov004_021bb7d0(Unk021bb7d0 *self, int arg);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov004_021bbe64(Unk021bb7d0 *self) {
    int row;
    int col;
    void *object;

    self->unk14 = 4;
    self->unk18 = 2;
    func_ov004_021bc284(self);
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 5; col++) {
            if (data_ov004_021be8c0[row][col].unk10 != 10 && data_ov004_021be8c0[row][col].unk4 >= 0) {
                object = Script_FindObject(self->script, 5, data_ov004_021be8c0[row][col].unk4 + 2);
                ScriptObject_SetValue(object, 3, data_ov004_021be8c0[row][col].unk0);
                ScriptObject_SetValue(object, 4, data_ov004_021be8c0[row][col].unk2 + 1);
                ScriptObject_SetValue(object, 12, data_ov004_021be8c0[row][col].unk8);
                ScriptObject_SetValue(object, 0, 7);
            }
        }
    }
    func_ov004_021bb7d0(self, 0);
    self->unk34 = 0;
    self->unk5C = -1;
    self->unk60 = 0;
    self->unk64 = 0;
    return 1;
}
