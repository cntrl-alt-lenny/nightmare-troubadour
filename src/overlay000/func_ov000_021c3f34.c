typedef struct {
    int unk0;
    char pad4[0x4];
    int unk8;
} Unk_0225d1d4;

extern Unk_0225d1d4 data_ov000_0225d1d4;

void func_ov000_021c3f34(int arg0) {
    data_ov000_0225d1d4.unk0 = arg0;
    data_ov000_0225d1d4.unk8 = 0;
}
