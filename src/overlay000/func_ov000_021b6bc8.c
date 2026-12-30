typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    u16 value;
    u16 total;
    u8 page;
} Ov000Curve;

u32 func_ov000_021b6bc8(Ov000Curve *bar) {
    return bar->value;
}
