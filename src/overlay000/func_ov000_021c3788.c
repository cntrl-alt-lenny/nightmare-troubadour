typedef struct {
    char pad0[0x2c];
    unsigned char unk2c;
    int unk30;
} Ov000State;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    unsigned char unk10;
    char pad11[7];
    unsigned int unk18_0 : 1;
    unsigned int unk18_1 : 1;
    unsigned int unk18_2 : 30;
} Struct_020192dc;

typedef struct {
    char pad0[0x4ac];
    int unk4ac;
} UnkStruct_02019a88;

extern Ov000State data_ov000_0225d1d4;
extern Struct_020192dc *func_020192dc(void);
extern UnkStruct_02019a88 *func_02019a88(void);

int func_ov000_021c3788(int *args) {
    Ov000State *state = &data_ov000_0225d1d4;
    Struct_020192dc *unk;

    state->unk30 = args[1];
    state->unk2c = args[2];
    if (state->unk30 == 1) {
        unk = func_020192dc();
        unk->unk4 = 1;
        unk->unk10 = state->unk2c;
        if (!unk->unk18_1) {
            func_02019a88()->unk4ac = 1;
        }
    }
    return 1;
}
