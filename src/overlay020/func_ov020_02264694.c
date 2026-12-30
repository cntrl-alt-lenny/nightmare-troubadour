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
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)

extern void *G2S_GetBG2ScrPtr(void);
extern const char data_ov020_0227edac[];

void func_ov020_02264694(Ov020Banner *banner) {
    char path[32];
    GraphicsLoadRequest load;

    GXS_SetGraphicsMode(5);
    REG_DB_BG2CNT &= ~3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4210;
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x800);
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4318;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x800);

    OS_SPrintf(path, data_ov020_0227edac, banner->index);
    func_0201bafc(&load);
    load.file = func_02006d98(path, 4);
    load.layer = 7;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    OS_SPrintf(path, data_ov020_0227edac, 1 - banner->index);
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
    Sound_PlayEffect(0x45, -1, 0, 1);
}
