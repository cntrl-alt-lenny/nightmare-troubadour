#include "game/background_load.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Struct_ov012_0225e880;

#define REG_DISPCNT (*(volatile u32 *)0x4000000)
#define REG_BG0CNT (*(volatile u16 *)0x4000008)
#define REG_DISPCNT_SUB (*(volatile u32 *)0x4001000)
#define REG_BG0CNT_SUB (*(volatile u16 *)0x4001008)

extern const char data_ov012_0225e864[];
extern Struct_ov012_0225e880 data_ov012_0225e880;
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern void Ov000_ShowPlanes(int screen, int planes);
extern u8 func_ov012_0225e664(int row, int column);
extern int func_ov012_0225e650(int value);
extern void func_ov000_021c1cd8(int arg0, int arg1, int arg2, int arg3, char *path);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_02005c1c(int arg);
extern void VBlank_SetCallback(void (*callback)(void));
extern void GX_DispOn(void);
extern void func_ov012_0225e634(void);

int func_ov012_0225e420(void) {
    REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x94;
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov012_0225e864, 4);
        load.layer = 0;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        load.useExtendedPalette = 1;
        load.extendedSlot = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    Ov000_ShowPlanes(0, 1);

    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0x94;
    {
        char path[0x100];
        GraphicsLoadRequest load;
        int row = func_ov012_0225e664(0, data_ov012_0225e880.unk1);
        int value = func_ov012_0225e650(data_ov012_0225e880.unk2);

        func_0201bafc(&load);
        func_ov000_021c1cd8(0, row, value, 0, path);
        load.file = func_02006d98(path, 4);
        load.layer = 5;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        load.useExtendedPalette = 1;
        load.extendedSlot = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    Ov000_ShowPlanes(1, 1);

    REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x200010;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(4, 2);
    Layer_SetSpriteMapping(9, 2);
    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & ~3) | 3;
    func_02005c1c(4);
    VBlank_SetCallback(func_ov012_0225e634);
    GX_DispOn();
    REG_DISPCNT_SUB |= 0x10000;
    return 1;
}
