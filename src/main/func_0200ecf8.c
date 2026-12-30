#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct ModelTexture ModelTexture;

typedef struct Object3d {
    char pad0[0x14];
    ModelTexture *textures;
    char pad18[0x50];
    u32 used : 1;
    u32 uploading : 1;
    u32 ready : 1;
    u32 unk68_3 : 29;
    char pad6c[0x14];
    u32 unk80_0 : 25;
    u32 textureMovePending : 1;
    u32 paletteMovePending : 1;
    u32 paletteAdjusted : 1;
    u32 unk80_28 : 4;
    char pad84[0xcc8];
    u32 textureMove[2];
    u32 paletteMove[2];
    void *paletteBackup;
    int adjustedPalette;
    struct Object3d *parent;
} Object3d;

extern Object3d data_02117d28[0x80];
extern void func_0200a278(void);

void func_0200ecf8(void) {
    MI_CpuClear32(data_02117d28, sizeof(data_02117d28));
    func_0200a278();
}
