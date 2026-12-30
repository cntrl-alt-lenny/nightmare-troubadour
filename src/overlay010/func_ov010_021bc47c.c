#include "game/memory_clear.h"
#include "game/ov010_shared.h"

extern void *G2S_GetBG3CharPtr(void);

int func_ov010_021bc47c(void *arg0) {
    MI_CpuClearFast((char *)G2S_GetBG3CharPtr() + 0x40, 0x3c00);
    return 1;
}
