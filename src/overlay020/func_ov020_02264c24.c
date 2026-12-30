#include "game/memory_clear.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct GraphicsFile GraphicsFile;

typedef struct {
    GraphicsFile *file;
    char pad4[4];
    void *map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 unk18_0 : 14;
    u32 extendedSlot : 3;
    u32 unk18_17 : 15;
    char pad1c[8];
} GraphicsLoadRequest;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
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

typedef int s32;
struct Mtx22 {
    int m[4];
};

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;
extern const char *const data_ov020_0227ed30[];
extern const char data_ov020_0227ede4[];
extern void func_020420c8(int *matrix, int x, int y);
extern void G2x_SetBGyAffine_(u32 regAddress, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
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
    x = data_02096fa8.unk4_3 ? -24 : 24;
    func_020420c8(matrix.m, 0xc00, 0xc00);
    G2x_SetBGyAffine_(0x04001030, &matrix, 128, 16, -x, -72);
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 8, 0x3f, 0, 16);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
}
