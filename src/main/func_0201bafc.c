typedef unsigned short u16;
typedef unsigned int u32;

typedef union {
    short s;
    u16 u;
} FillValue;

extern void func_0204aab8(unsigned short value, void *dst, int size);

int func_0201bafc(void *dest) {
    FillValue fill;

    fill.s = 0;
    func_0204aab8(fill.u, dest, 0x24);
    return 0;
}
