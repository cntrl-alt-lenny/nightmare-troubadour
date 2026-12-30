typedef struct {
    char pad0[0x14];
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    char pad24[0x120];
    int unk144;
} Ov000Work;

extern Ov000Work data_ov000_0225a6fc;

void func_ov000_021b8c0c(int value) {
    data_ov000_0225a6fc.unk144 = value;
}
