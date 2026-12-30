#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    char pad24[0x34];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    void *map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short useExtendedPalette : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    unsigned int unk18_0 : 14;
    unsigned int extendedSlot : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

extern CardText gCardText;
extern u16 data_02060934[];
extern const char data_02069d58[];
extern const char data_02069d70[];
extern BOOL Wireless_HasActivity(void);
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern int Layer_IsSubBackground(int layer);
extern int Layer_GetBackgroundPlaneBit(int layer);
extern void Layer_SetScroll(u32 layer, u32 x, u32 y);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_02028d60(int visible) {
    gCardText.unk0 = visible;
    if (Layer_IsSubBackground(gCardText.unk5C)) {
        u32 enabled = REG_DB_DISPCNT & 0x1f00;
        int background = Layer_GetBackgroundPlaneBit(gCardText.unk5C);
        int foreground = Layer_GetBackgroundPlaneBit(gCardText.unk60);

        enabled = (enabled >> 8) & ~(background | foreground);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (enabled << 8);
    } else {
        u32 enabled = REG_DISPCNT & 0x1f00;
        int background = Layer_GetBackgroundPlaneBit(gCardText.unk5C);
        int foreground = Layer_GetBackgroundPlaneBit(gCardText.unk60);

        enabled = (enabled >> 8) & ~(background | foreground);
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (enabled << 8);
    }
    if (!gCardText.unk0) {
        return;
    }
    gCardText.unk18 = -1;
    gCardText.unk1C = -1;
    Layer_SetScroll(gCardText.unk5C, 0, 0);
    MI_CpuClearFast(Layer_GetTiles(gCardText.unk5C), 0x20);
    MI_CpuClearFast(Layer_GetMap(gCardText.unk5C), 0x600);
    Layer_SetScroll(gCardText.unk60, -4, 0);
    MI_CpuClearFast(Layer_GetMap(gCardText.unk60), 0x600);
    if (Layer_IsSubBackground(gCardText.unk5C)) {
        GXS_LoadBGPltt(data_02060934, 0x120, 0x20);
        GXS_LoadBGPltt(data_02060934, 0x140, 0x20);
    } else {
        GX_LoadBGPltt(data_02060934, 0x120, 0x20);
        GX_LoadBGPltt(data_02060934, 0x140, 0x20);
    }
    {
        GraphicsLoadRequest load;
        void *file = func_02006d98(data_02069d58, 4);

        func_0201bafc(&load);
        load.file = file;
        load.layer = (u16)gCardText.unk5C;
        load.map = (void *)-1;
        load.tileOffset = 0x4700;
        load.paletteOffset = 0x1a0;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    if (Wireless_HasActivity()) {
        GraphicsLoadRequest load;
        void *file = func_02006d98(data_02069d70, 4);

        func_0201bafc(&load);
        load.file = file;
        load.layer = (u16)gCardText.unk5C;
        load.map = (void *)-1;
        load.tileOffset = 0x20;
        load.paletteOffset = 0x1c0;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    gCardText.unk4 = -1;
    gCardText.unk20 = gCardText.unk4 > 0 ? 1 : 0;
}
