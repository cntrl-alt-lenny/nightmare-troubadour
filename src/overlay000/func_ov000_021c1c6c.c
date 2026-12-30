typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 4;
    u32 unk0_4 : 28;
} Unk0225cf34;

extern Unk0225cf34 data_ov000_0225cf34;

/* The field has four bits and the value is shifted by twelve, so it is always 0. */
void func_ov000_021c1c6c(int value) {
    data_ov000_0225cf34.unk0_0 = (unsigned int)value << 12;
}
