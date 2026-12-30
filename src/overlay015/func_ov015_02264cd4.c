#include "game/graphics_file.h"
#include "game/ov000_shared.h"

extern Ov015State data_ov015_0226b4a8;

extern void *Layer_GetTiles(int layer);

void func_ov015_02264cd4(int slot, int id) {
    char *dst = (char *)Layer_GetTiles(4) + 0x2100 + slot * 0x100;

    MIi_CpuCopyFast(GraphicsFile_GetSpriteTiles(data_ov015_0226b4a8.unk3AC) + (id - 1) * 0x100, dst, 0x100);
}
