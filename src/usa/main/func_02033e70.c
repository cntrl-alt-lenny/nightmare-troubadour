#include <nitro/mi.h>
#include "../game/oam_buffers.h"

typedef unsigned short u16;

extern u16 data_021ab5b0[0x200];
extern u16 data_021abaf0[0x200];
extern u16 data_021ac030[0x200];
extern u16 data_021ab9f0[0x80];
extern u16 data_021abf30[0x80];
extern u16 data_021ab9b0[0x20];
extern u16 data_021abef0[0x20];
extern u16 data_021ac430[0x20];

void func_02033e70(void) {
    MI_CpuFill16(data_021ab5b0, 0xc0, sizeof(data_021ab5b0));
    MI_CpuFill16(data_021abaf0, 0xc0, sizeof(data_021abaf0));
    MI_CpuFill16(data_021ac030, 0xc0, sizeof(data_021ac030));
    MI_CpuFill16(gNNS_G2dOamManagerBuffers[0].spriteOwner, 0xffff, sizeof(gNNS_G2dOamManagerBuffers[0].spriteOwner));
    MI_CpuFill16(data_021ab9f0, 0xffff, sizeof(data_021ab9f0));
    MI_CpuFill16(data_021abf30, 0xffff, sizeof(data_021abf30));
    MI_CpuFill16(data_021ab9b0, 0xffff, sizeof(data_021ab9b0));
    MI_CpuFill16(data_021abef0, 0xffff, sizeof(data_021abef0));
    MI_CpuFill16(data_021ac430, 0xffff, sizeof(data_021ac430));
}
