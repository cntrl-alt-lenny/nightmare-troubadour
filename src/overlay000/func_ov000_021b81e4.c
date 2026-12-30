typedef struct {
    char pad0[0x3e];
    unsigned short unk3e;
} Unk0225a7fc;

extern Unk0225a7fc data_ov000_0225a7fc;

int func_ov000_021b81e4(void) {
    return data_ov000_0225a7fc.unk3e;
}
