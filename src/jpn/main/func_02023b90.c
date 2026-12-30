#include "../game/script_objects.h"
#include <nitro/mi.h>

extern ModelTexture data_0219a4d4;

int func_02023b90(void) {
    ModelTexture *const texture = &data_0219a4d4;
    MI_CpuClear32(&data_0218f0d4, sizeof(data_0218f0d4));
    texture->format = 5;
    texture->width = 0x80;
    texture->height = 0x80;
    texture->opaque = 0;
    return 1;
}
