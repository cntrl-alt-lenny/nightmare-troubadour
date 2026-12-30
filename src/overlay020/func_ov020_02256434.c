#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int (*SceneStep)(void);

typedef struct {
    int step;
    u32 unk4;
} Unk_02282ac8;

typedef struct {
    char pad0[0x1ec];
} Ov020DuelInfo;

typedef struct {
    char pad0[0xb70];
    int duelType;
    u32 puzzle;
    char padB78[0xc];
    int duelResult;
} Struct_02094160;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Ov020DuelInfo gOv020_DuelInfo;
extern char data_02094d6c[];
extern Struct_02094160 gSharedState;
extern u32 data_02097c2c[];
extern u32 data_02097c34[];

extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern int func_0201f2cc(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern int func_0202e214(u32 id, int frames);
extern void Scene_SetFunction(SceneStep scene);
extern int func_020119d4(void);

int func_ov020_02256434(void) {
    data_ov020_02282ac8.unk4++;
    if (data_ov020_02282ac8.unk4 < 16) {
        GXx_SetMasterBrightness_((u16 *)0x0400006c, -data_ov020_02282ac8.unk4);
        GXx_SetMasterBrightness_((u16 *)0x0400106c, -data_ov020_02282ac8.unk4);
        return 0;
    }
    *(volatile u32 *)0x04000000 = *(volatile u32 *)0x04000000 & ~0xe000;
    GXx_SetMasterBrightness_((u16 *)0x0400006c, 0);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, 0);
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x3f, -16);
    MI_CpuClearFast((void *)0x05000000, 0x400);
    MI_CpuClearFast((void *)0x05000400, 0x400);
    func_0201f2cc();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    Copy32(&gOv020_DuelInfo, data_02094d6c, sizeof(gOv020_DuelInfo));
    *(volatile u32 *)0x04000000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04000014 = 0;
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u32 *)0x0400001c = 0;
    *(volatile u32 *)0x04001010 = 0;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u32 *)0x0400101c = 0;
    *(volatile u32 *)0x04001000 &= ~0xe000;
    func_0202e214(0x08f00000, 0);
    if (gSharedState.duelType == 3) {
        u32 entry = gSharedState.puzzle;
        data_02097c2c[entry >> 5] |= 1u << (entry & 31);
        if (gSharedState.duelResult == 1) {
            data_02097c34[entry >> 5] |= 1u << (entry & 31);
        }
    }
    Scene_SetFunction(func_020119d4);
    return 0;
}
