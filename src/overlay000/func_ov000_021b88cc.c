typedef struct {
    char pad0[0x14];
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
} Ov000Work;

extern Ov000Work data_ov000_0225a6fc;

void func_ov000_021b88cc(int a, int b, int c, int d) {
    data_ov000_0225a6fc.unk14 = a;
    data_ov000_0225a6fc.unk18 = b;
    data_ov000_0225a6fc.unk1c = d;
    data_ov000_0225a6fc.unk20 = c;
}
