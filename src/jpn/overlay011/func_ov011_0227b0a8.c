typedef struct {
    int unk0;
    unsigned char pad4[0x10];
} UnkStruct_0227b390;

extern UnkStruct_0227b390 data_ov011_0228fff0[];

void func_ov011_0227b0a8(int index) {
    data_ov011_0228fff0[index].unk0 |= 4;
}
