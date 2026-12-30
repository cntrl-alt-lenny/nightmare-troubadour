#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
    char pad4c[0x2c];
    int unk78;
    char pad7c[0x1150];
    int unk11cc[2][7];
    int unk1204[2];
    char pad120c[0x1c];
    u16 unk1228[2][0x280];
    u16 unk1c28[0x280];
    u16 unk2128[0x80];
    u16 unk2228[][0x80];
} UnkOv022_02267e44;

typedef struct {
    int unk0;
    u32 language : 3;
} Struct_02096fa8;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Struct_02096fa8 data_02096fa8;

extern u16 *G2S_GetBG2ScrPtr(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);

void func_ov022_0226797c(int screen) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int row;

    if (screen < 2) {
        MIi_CpuCopyFast(scene->unk1228[screen], G2S_GetBG2ScrPtr(), 0x500);
        MIi_CpuCopyFast(scene->unk2128, G2S_GetBG2ScrPtr() + 0x280, 0x100);
        return;
    }
    MIi_CpuCopyFast(scene->unk1c28, G2S_GetBG2ScrPtr(), 0x500);
    MI_CpuClearFast(G2S_GetBG2ScrPtr() + 0x280, 0x100);
    for (row = 0; row < 4; row++) {
        int width = data_02096fa8.language >= 1 ? 0x13 : 0x11;

        u16 *dst = G2S_GetBG2ScrPtr() + (row + 0x14) * 0x20 + 0x14 - width;
        MIi_CpuCopy16(&scene->unk2228[screen - 2][row * 0x20], dst, width * 2);
    }
}
