#include "game/background_load.h"
#include "game/memory_clear.h"
#include "game/save.h"

extern void *func_02006d98(const char *name, int align);
extern void func_02006d70(void *arg0);

typedef struct {
    int unk0;
    int index;
} Ov020Banner;

typedef struct SoundEntry SoundEntry;

extern void GXS_SetGraphicsMode(unsigned int v);
extern void *G2S_GetBG3ScrPtr(void);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
struct Mtx22 {
    int m[4];
};

extern const char *const data_ov020_0227ed30[];
extern const char data_ov020_0227ede4[];
extern void func_020420c8(int *matrix, int x, int y);
extern void G2x_SetBGyAffine_(void *reg, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
                              s32 scrollX, s32 scrollY);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);

void func_ov020_02264c24(Ov020Banner *banner) {
    char path[32];
    GraphicsLoadRequest load;
    struct Mtx22 matrix;
    int x;
    u32 planes;

    GXS_SetGraphicsMode(5);
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4310;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x800);
    OS_SPrintf(path, data_ov020_0227ede4, data_ov020_0227ed30[banner->index]);
    func_0201bafc(&load);
    load.file = func_02006d98(path, 4);
    load.layer = 8;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    if (banner->index == 3) {
        Sound_PlayEffect(0x31, -1, 0, 1);
    }
    x = gSave.unk4_3 ? -24 : 24;
    func_020420c8(matrix.m, 0xc00, 0xc00);
    G2x_SetBGyAffine_((void *)0x04001030, &matrix, 128, 16, -x, -72);
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 8, 0x3f, 0, 16);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
}
