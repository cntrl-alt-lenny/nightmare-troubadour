#include "game/memory_clear.h"
#include "game/save.h"
#include <nitro/mi.h>
#include "game/ov022_shared.h"

extern u16 *G2S_GetBG2ScrPtr(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov022_0226797c(int screen) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    int row;

    if (screen < 2) {
        MIi_CpuCopyFast(scene->unk1228[screen], G2S_GetBG2ScrPtr(), 0x500);
        MIi_CpuCopyFast(scene->unk2128, G2S_GetBG2ScrPtr() + 0x280, 0x100);
        return;
    }
    MIi_CpuCopyFast(scene->unk1c28, G2S_GetBG2ScrPtr(), 0x500);
    MI_CpuClearFast(G2S_GetBG2ScrPtr() + 0x280, 0x100);
    for (row = 0; row < 4; row++) {
        int width = gSave.language >= 1 ? 0x13 : 0x11;

        u16 *dst = G2S_GetBG2ScrPtr() + (row + 0x14) * 0x20 + 0x14 - width;
        MIi_CpuCopy16(&scene->unk2228[screen - 2][row * 0x20], dst, width * 2);
    }
}
