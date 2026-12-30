#include <nitro/mi.h>

typedef unsigned int u32;

extern int func_0202604c(void);
extern u32 data_021a9274[0x1d8];

int func_020268a8(void) {
    MI_CpuClear32(data_021a9274, sizeof(data_021a9274));
    func_0202604c();
    return 1;
}
