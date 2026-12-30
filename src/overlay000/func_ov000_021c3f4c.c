#include "game/memory_clear.h"
#include "game/save.h"

/* The shared nine-bit field changes the initial store from a single-bit update. */
typedef struct {
    int unk0;
    char pad4[4];
    int unk8;
    char padc[0xc];
    u32 unk18_0 : 1;
    u32 unk18_1 : 31;
    char pad1c[0x24];
} Script;

extern Script data_ov000_0225d1d4;
extern void func_ov000_021c40b4(int language);

void func_ov000_021c3f4c(void) {
    MI_CpuClear32(&data_ov000_0225d1d4, sizeof(Script));
    data_ov000_0225d1d4.unk18_0 = 1;
    func_ov000_021c40b4(gSave.language);
}
