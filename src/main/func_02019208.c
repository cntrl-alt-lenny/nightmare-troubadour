typedef unsigned short u16;

typedef struct {
    char pad0[0xc];
    u16 unkc;
    char pade[0xa];
} UnkEntry_02019a88;

typedef struct {
    UnkEntry_02019a88 unk0[41];
    char pad3d8[0xb4];
    int unk48c;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

typedef struct {
    u16 unk0;
    char pad2[0x1a];
} UnkStruct_0206131c;

extern UnkStruct_0206131c data_0206131c[];

void func_02019208(int a) {
    UnkStruct_02019a88 *state = func_02019a88();
    int i = a - 1;

    state->unk0[i].unkc = data_0206131c[i].unk0;
}
