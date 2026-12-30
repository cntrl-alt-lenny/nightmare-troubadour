#include "game/script_objects.h"
#include <nitro/mi.h>

extern ScriptModel data_02190a94[0x80];
extern ModelTexture data_0219be94;

int func_02023d80(void) {
    ModelTexture *const texture = &data_0219be94;
    MI_CpuClear32(data_02190a94, sizeof(data_02190a94) + sizeof(*texture));
    texture->format = 5;
    texture->width = 0x80;
    texture->height = 0x80;
    texture->opaque = 0;
    return 1;
}
