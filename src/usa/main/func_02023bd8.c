#include "../game/script_objects.h"
#include <nitro/mi.h>

extern ModelTexture data_0219a5d4;

int func_02023bd8(void) {
    ModelTexture *const texture = &data_0219a5d4;
    MI_CpuClear32(&data_0218f1d4, sizeof(data_0218f1d4));
    texture->format = 5;
    texture->width = 0x80;
    texture->height = 0x80;
    texture->opaque = 0;
    return 1;
}
