typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 31;
} Ov000Flags;

void func_ov000_021b6bd0(Ov000Flags *flags, u32 value) {
    flags->unk0_0 = value;
}
