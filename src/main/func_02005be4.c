#include "game/memory_clear.h"

extern void func_02007418(int group);
extern char *data_02093dc8[9][2];

void func_02005be4(void) {
    func_02007418(2);
    MI_CpuClear32(data_02093dc8, 0x28);
}
