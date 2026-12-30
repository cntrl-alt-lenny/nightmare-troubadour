typedef unsigned short u16;
typedef unsigned int u32;

typedef union {
    short s;
    u16 u;
} FillValue;

extern u16 data_021ada18[0x200];
extern u16 data_021adf58[0x200];
extern u16 data_021ae498[0x200];
extern u16 gNNS_G2dOamManagerBuffers[0x80];
extern u16 data_021ade58[0x80];
extern u16 data_021ae398[0x80];
extern u16 data_021ade18[0x20];
extern u16 data_021ae358[0x20];
extern u16 data_021ae898[0x20];

extern void MIi_CpuClear16(unsigned short value, void *dst, int size);

static inline void Fill16(int value, void *dst, int size) {
    FillValue fill;

    fill.u = value;
    MIi_CpuClear16(fill.s,dst, size);
}

void func_02035eec(void) {
    Fill16(0xc0, data_021ada18, sizeof(data_021ada18));
    Fill16(0xc0, data_021adf58, sizeof(data_021adf58));
    Fill16(0xc0, data_021ae498, sizeof(data_021ae498));
    Fill16(0xffff, gNNS_G2dOamManagerBuffers, sizeof(gNNS_G2dOamManagerBuffers));
    Fill16(0xffff, data_021ade58, sizeof(data_021ade58));
    Fill16(0xffff, data_021ae398, sizeof(data_021ae398));
    Fill16(0xffff, data_021ade18, sizeof(data_021ade18));
    Fill16(0xffff, data_021ae358, sizeof(data_021ae358));
    Fill16(0xffff, data_021ae898, sizeof(data_021ae898));
}
