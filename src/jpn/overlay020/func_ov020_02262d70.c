#include "../game/scene2d.h"
#include "nitro/g2.h"
#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/shared_scene.h"

extern void *func_02006c8c(const char *name, int align);
extern void func_02006c64(void *arg0);
extern const char data_ov020_0227c7b8[];
extern const char data_ov020_0227c7d4[];
extern const char data_ov020_0227c7f0[];
extern const char data_ov020_0227c80c[];
extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern void GX_SetBankForBG(int banks);
extern u16 *G2_GetBG3ScrPtr(void);
extern u16 *G2S_GetBG2ScrPtr(void);
extern u16 *G2S_GetBG3ScrPtr(void);
extern void GXS_SetGraphicsMode(unsigned int v);

void func_ov020_02262d70(void) {
    GraphicsLoadRequest mainLoad, subLoad;
    void *firstFile, *secondFile;

    if (gSharedState.fieldBackground >= 10 && gSharedState.fieldBackground <= 13) {
        firstFile = func_02006c8c(data_ov020_0227c7b8, 4);
        secondFile = func_02006c8c(data_ov020_0227c7d4, 4);
    } else {
        firstFile = func_02006c8c(data_ov020_0227c7f0, 4);
        secondFile = func_02006c8c(data_ov020_0227c80c, 4);
    }

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x33, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x33, -16);
    Vram_ResetBgBanks();
    Vram_ResetObjBanks();
    GX_SetBankForBG(0x60);
    REG_BG2OFS = 0;
    REG_BG2CNT &= ~3;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x780;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);
    REG_BG3OFS = 0;
    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0xf84;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);

    func_0201b900(&mainLoad);
    mainLoad.layer = 2;
    mainLoad.map = 0;
    mainLoad.tileOffset = 0;
    mainLoad.paletteOffset = 0;
    mainLoad.file = firstFile;
    GraphicsLoad_Run(&mainLoad);

    func_0201b900(&mainLoad);
    mainLoad.layer = 3;
    mainLoad.map = 0;
    mainLoad.tileOffset = 0;
    mainLoad.paletteOffset = -1;
    mainLoad.file = secondFile;
    GraphicsLoad_Run(&mainLoad);

    GXS_SetGraphicsMode(5);
    REG_DB_BG2CNT &= ~3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4210;
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x800);
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4318;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x800);

    func_0201b900(&subLoad);
    subLoad.layer = 7;
    subLoad.map = 0;
    subLoad.tileOffset = 0;
    subLoad.useExtendedPalette = 1;
    subLoad.extendedSlot = -1;
    subLoad.paletteOffset = 0x200;
    subLoad.file = firstFile;
    GraphicsLoad_Run(&subLoad);

    func_0201b900(&subLoad);
    subLoad.layer = 8;
    subLoad.map = 0;
    subLoad.tileOffset = 0;
    subLoad.useExtendedPalette = 1;
    subLoad.extendedSlot = -1;
    subLoad.paletteOffset = 0x200;
    subLoad.file = secondFile;
    GraphicsLoad_Run(&subLoad);

    func_02006c64(firstFile);
    func_02006c64(secondFile);
}
