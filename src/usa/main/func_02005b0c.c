#include <nitro/mi.h>

extern void func_0200733c(int group);
extern char *data_02092508[9][2];

void func_02005b0c(void) {
    func_0200733c(2);
    MI_CpuClear32(data_02092508, 0x28);
}
