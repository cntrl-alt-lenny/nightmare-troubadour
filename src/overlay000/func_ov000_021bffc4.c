#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x14];
    u32 unk14_0 : 4;
    u32 unk14_4 : 8;
    u32 unk14_12 : 8;
    u32 unk14_20 : 5;
    u32 unk14_25 : 5;
    u32 unk14_30 : 2;
    u32 unk18_0 : 4;
    u32 unk18_4 : 28;
    u8 unk1c;
} Background;

extern Background data_ov000_0225cf3c;

void func_ov000_021bffc4(void) {
    MI_CpuClear32(&data_ov000_0225cf3c, sizeof(data_ov000_0225cf3c));
}
