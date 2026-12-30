typedef unsigned short u16;
typedef unsigned int u32;

typedef struct G2dSrtControl {
    int unk0;
    int scaleX;
    int scaleY;
    unsigned char padc[0x10];
} G2dSrtControl;

typedef union {
    short s;
    u16 u;
} FillValue;

extern void MIi_CpuClear16(unsigned short value, void *dst, int size);

void NNSi_G2dSrtcSetInitialValue(G2dSrtControl *control) {
    FillValue fill;

    fill.s = 0;
    MIi_CpuClear16(fill.u, &control->scaleX, 24);
    control->scaleX = 0x1000;
    control->scaleY = 0x1000;
}
