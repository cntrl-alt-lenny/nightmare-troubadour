typedef unsigned short u16;
typedef unsigned int u32;

typedef union {
    short s;
    u16 u;
} FillValue;

extern void func_0204aab8(u16 value, void *dest, u32 size);

void func_ov000_021b9c68(void *dest) {
    FillValue fill;

    fill.s = 0;
    func_0204aab8(fill.u, dest, 0x24);
}
