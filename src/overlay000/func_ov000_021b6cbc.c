typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xc];
    u32 unkC_0 : 17;
    u32 unkC_17 : 9;
    u32 unkC_26 : 6;
} Ov000Curve;

u32 func_ov000_021b6cbc(Ov000Curve *bar) {
    return bar->unkC_17;
}
