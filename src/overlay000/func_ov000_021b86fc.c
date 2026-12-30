typedef struct {
    char pad0[0x13e];
    unsigned short unk13e;
    int unk140_0 : 4;
    unsigned int unk140_4 : 3;
    unsigned int unk140_7 : 1;
} Unk0225a6fc;

extern Unk0225a6fc data_ov000_0225a6fc;

void func_ov000_021b86fc(int arg0) {
    Unk0225a6fc *work = &data_ov000_0225a6fc;

    work->unk140_0 = (short)arg0;
    if (arg0 == 4) {
        work->unk13e = 0xffff;
    }
}
