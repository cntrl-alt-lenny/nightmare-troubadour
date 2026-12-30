typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 2;
    u32 unk0_2 : 4;
    u32 unk0_6 : 26;
} Ov000Flags;

u32 func_ov000_021b6bf8(Ov000Flags *flags) {
    return flags->unk0_2;
}
