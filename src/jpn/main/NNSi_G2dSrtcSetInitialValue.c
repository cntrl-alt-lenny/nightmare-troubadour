#include <nitro/mi.h>
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct G2dSrtControl {
    int unk0;
    int scaleX;
    int scaleY;
    unsigned char padc[0x10];
} G2dSrtControl;

void NNSi_G2dSrtcSetInitialValue(G2dSrtControl *control) {

    MI_CpuClear16(&control->scaleX, 24);
    control->scaleX = 0x1000;
    control->scaleY = 0x1000;
}
