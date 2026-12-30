#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct {
    int unk0;
    char pad4[4];
    int unk8;
    char padc[0xc];
    u32 unk18_0 : 1;
    u32 unk18_1 : 31;
    char pad1c[0x24];
} Script;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    char pad8[0x5c4];
    unsigned char unk5cc_0 : 3;
    unsigned char unk5cc_3 : 3;
} Struct_02096fa8;

extern Script data_ov000_0225d1d4;
extern Struct_02096fa8 data_02096fa8;
extern void func_ov000_021c40b4(int language);

void func_ov000_021c3f4c(void) {
    MI_CpuClear32(&data_ov000_0225d1d4, sizeof(Script));
    data_ov000_0225d1d4.unk18_0 = 1;
    func_ov000_021c40b4(data_02096fa8.unk4_0);
}
