#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct {
    char pad0[0x6b8];
    int unk6B8, unk6BC;
    char pad6C0[4];
    int unk6C4, unk6C8;
    char pad6CC[0xc];
    u32 unk6D8_0 : 1;
    u32 unk6D8_1 : 1;
    u32 unk6D8_2 : 1;
} Ov000State;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

extern Ov000State data_ov000_0225c858;
extern Entry data_ov000_0225b8e8[0x6e];
extern unsigned char data_ov000_0225bc58[0x78];

void func_ov000_021bd7e8(void) {
    Ov000State *state = &data_ov000_0225c858;

    state->unk6B8 = 0;
    state->unk6C4 = 0;
    state->unk6BC = 0;
    state->unk6C8 = 0;
    state->unk6D8_1 = 0;
    MI_CpuClear32(data_ov000_0225b8e8, sizeof(data_ov000_0225b8e8));
    MI_CpuClear32(data_ov000_0225bc58, sizeof(data_ov000_0225bc58));
}
