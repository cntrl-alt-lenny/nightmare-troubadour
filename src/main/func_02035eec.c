#include <nitro/mi.h>
#include "game/oam_buffers.h"

typedef unsigned short u16;

extern u16 data_021ada18[0x200];
extern u16 data_021adf58[0x200];
extern u16 data_021ae498[0x200];
extern u16 data_021ade58[0x80];
extern u16 data_021ae398[0x80];
extern u16 data_021ade18[0x20];
extern u16 data_021ae358[0x20];
extern u16 data_021ae898[0x20];

void func_02035eec(void) {
    MI_CpuFill16(data_021ada18, 0xc0, sizeof(data_021ada18));
    MI_CpuFill16(data_021adf58, 0xc0, sizeof(data_021adf58));
    MI_CpuFill16(data_021ae498, 0xc0, sizeof(data_021ae498));
    MI_CpuFill16(gNNS_G2dOamManagerBuffers[0].spriteOwner, 0xffff, sizeof(gNNS_G2dOamManagerBuffers[0].spriteOwner));
    MI_CpuFill16(data_021ade58, 0xffff, sizeof(data_021ade58));
    MI_CpuFill16(data_021ae398, 0xffff, sizeof(data_021ae398));
    MI_CpuFill16(data_021ade18, 0xffff, sizeof(data_021ade18));
    MI_CpuFill16(data_021ae358, 0xffff, sizeof(data_021ae358));
    MI_CpuFill16(data_021ae898, 0xffff, sizeof(data_021ae898));
}
