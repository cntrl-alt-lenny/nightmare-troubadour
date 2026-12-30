#include <nitro/mi.h>

extern void func_0200730c(int group);
extern char *data_020924a8[9][2];

void func_02005adc(void) {
    func_0200730c(2);
    MI_CpuClear32(data_020924a8, 0x28);
}
