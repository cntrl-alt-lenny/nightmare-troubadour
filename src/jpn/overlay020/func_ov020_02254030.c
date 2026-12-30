#include "../game/scene2d.h"
#include "../game/ov020_duel_info.h"
#include "../game/shared_scene.h"
#include "../game/ov020_shared.h"
#include <nitro/mi.h>

typedef int s32;
typedef int (*SceneStep)(void);

extern char data_0209344c[];
extern u32 data_0209630c[];
extern u32 data_02096314[];

extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern int func_0201f0dc(void);
extern void func_020279e4(void);
extern void func_02005adc(void);
extern void func_020073ac(void);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern int func_0202de00(u32 id, int frames);
extern void Scene_SetFunction(SceneStep scene);
extern int func_020117e0(void);

int func_ov020_02254030(void) {
    data_ov020_02280448.unk4++;
    if (data_ov020_02280448.unk4 < 16) {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -data_ov020_02280448.unk4);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -data_ov020_02280448.unk4);
        return 0;
    }
    REG_DISPCNT = REG_DISPCNT & ~0xe000;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    MI_CpuClearFast(BG_PALETTE(0), 0x400);
    MI_CpuClearFast(DB_BG_PALETTE(0), 0x400);
    func_0201f0dc();
    func_020279e4();
    func_02005adc();
    func_020073ac();
    Copy32(&gOv020_DuelInfo, data_0209344c, sizeof(gOv020_DuelInfo));
    REG_DISPCNT &= ~0x1f00;
    REG_DB_DISPCNT &= ~0x1f00;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    REG_BG1OFS = 0;
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
    REG_DB_DISPCNT &= ~0xe000;
    func_0202de00(0x08f00000, 0);
    if (gSharedState.duelType == 3) {
        u32 entry = gSharedState.puzzle;
        data_0209630c[entry >> 5] |= 1u << (entry & 31);
        if (gSharedState.duelResult == 1) {
            data_02096314[entry >> 5] |= 1u << (entry & 31);
        }
    }
    Scene_SetFunction(func_020117e0);
    return 0;
}
