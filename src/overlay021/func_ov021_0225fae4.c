#include "game/memory_clear.h"

typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_DISPCNT (*(vu32 *)0x4000000)
#define REG_BG2CNT (*(vu16 *)0x400000c)
#define REG_BG2OFS (*(vu32 *)0x4000018)
#define REG_DB_DISPCNT (*(vu32 *)0x4001000)
#define REG_DB_BG2CNT (*(vu16 *)0x400100c)
#define REG_DB_BG2OFS (*(vu32 *)0x4001018)

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    unsigned int unk18_0 : 14;
    unsigned int unk18_14 : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

extern const char data_ov021_02262140[];
extern void *G2_GetBG2CharPtr(void);
extern void *G2_GetBG2ScrPtr(void);
extern void *G2S_GetBG2CharPtr(void);
extern void *G2S_GetBG2ScrPtr(void);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern int func_0202e214(u32 id, int frames);

void func_ov021_0225fae4(void) {
    GraphicsLoadRequest load;
    u32 planes;

    REG_BG2OFS = 0;
    REG_BG2CNT &= ~3;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x20c;
    MI_CpuClearFast(G2_GetBG2CharPtr(), 0x20);
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x600);
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT &= ~3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x20c;
    MI_CpuClearFast(G2S_GetBG2CharPtr(), 0x20);
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x600);

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov021_02262140, 4);
    load.layer = 2;
    load.map = -1;
    load.paletteOffset = -1;
    load.tileOffset = 0x20;
    GraphicsLoad_Run(&load);
    load.layer = 7;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 4) << 8);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 4) << 8);
    func_0202e214(0x8f00000, 0x28);
}
