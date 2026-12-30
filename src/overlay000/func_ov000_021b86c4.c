typedef struct {
    char pad0[0x13e];
    unsigned short unk13e;
    int unk140_0 : 4;
    unsigned int unk140_4 : 3;
    unsigned int unk140_7 : 1;
} Unk0225a6fc;

extern Unk0225a6fc data_ov000_0225a6fc;

int func_ov000_021b86c4(void) {
    return data_ov000_0225a6fc.unk140_7;
}
