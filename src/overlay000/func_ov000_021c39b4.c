typedef struct {
    unsigned int unk0_0 : 1;
    unsigned int unk0_1 : 8;
    unsigned int unk0_9 : 23;
} Flags;

extern Flags data_ov000_0225d1ec;

int func_ov000_021c39b4(void) {
    data_ov000_0225d1ec.unk0_1--;
    return 1;
}
