/* GraphicsLoad_CopyMap: copies a map to a background layer. `target` is an offset in the memory of the
 * layer, or an address if one of its upper 12 bits is set. Layer 4 has no
 * case here. */
#include "../game/display_load.h"
#include "../game/graphics_file.h"
#include "../game/vram_banks.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

extern void func_020484c8(const void *start, unsigned int size);

extern void Vram_LoadBg0Map(const void *src, int offset, unsigned int size);

void GraphicsLoad_CopyMap(const void *src, int layer, void *target, unsigned int size) {
    if ((unsigned int)target & 0xfff00000) {
        MIi_CpuCopy16(src, target, size);
        return;
    }
    func_020484c8(src, size);
    switch (layer) {
    case 0: Vram_LoadBg0Map(src, (int)target, size); break;
    case 1: GX_LoadBG1Scr(src, (int)target, size); break;
    case 2: GX_LoadBG2Scr(src, (int)target, size); break;
    case 3: GX_LoadBG3Scr(src, (int)target, size); break;
    case 5: GXS_LoadBG0Scr(src, (int)target, size); break;
    case 6: GXS_LoadBG1Scr(src, (int)target, size); break;
    case 7: Vram_LoadSubBg2Map(src, (int)target, size); break;
    case 8: Vram_LoadSubBg3Map(src, (int)target, size); break;
    }
}
