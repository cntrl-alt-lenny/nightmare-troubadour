#include <nitro/mi.h>

typedef unsigned int u32;

extern int func_02026004(void);
extern u32 data_021a9174[0x1d8];

int func_02026860(void) {
    MI_CpuClear32(data_021a9174, sizeof(data_021a9174));
    func_02026004();
    return 1;
}
