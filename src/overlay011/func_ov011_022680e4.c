typedef unsigned int u32;

typedef struct {
    unsigned char pad0[0xdc];
} Ov000Unk;

typedef struct {
    Ov000Unk unk0;
    Ov000Unk unkdc;
    unsigned char pad1b8[8];
} UnkStruct_0227cf08;

extern UnkStruct_0227cf08 data_ov011_0227cf08[1];
extern void func_ov000_021bb6b4(Ov000Unk *obj, unsigned int value);

void func_ov011_022680e4(u32 value) {
    int i;

    for (i = 0; i < sizeof(data_ov011_0227cf08) / sizeof(data_ov011_0227cf08[0]); i++) {
        func_ov000_021bb6b4(&data_ov011_0227cf08[i].unk0, value);
        func_ov000_021bb6b4(&data_ov011_0227cf08[i].unkdc, value);
    }
}
