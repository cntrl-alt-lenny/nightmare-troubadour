#include <nitro/mi.h>
#include "../game/ov000_shared.h"

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

extern Entry data_ov000_02272948[0x6e];
extern unsigned char data_ov000_02272cb8[0x78];

void func_ov000_021bb73c(void) {
    Ov000_0225c858 *state = &data_ov000_022738b8;

    state->unk6B8 = 0;
    state->unk6C4 = 0;
    state->unk6BC = 0;
    state->unk6C8 = 0;
    state->unk6D8_1 = 0;
    MI_CpuClear32(data_ov000_02272948, sizeof(data_ov000_02272948));
    MI_CpuClear32(data_ov000_02272cb8, sizeof(data_ov000_02272cb8));
}
