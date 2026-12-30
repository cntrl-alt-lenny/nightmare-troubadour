#include "../game/graphics_file.h"
#include "../game/background_load.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include "../game/card_text.h"

extern u16 data_0205fc08[];
extern const char data_020690b8[];
extern const char data_020690d0[];
extern BOOL Wireless_HasActivity(void);
extern void Layer_SetScroll(u32 layer, u32 x, u32 y);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void *func_02006c8c(const char *name, int align);
extern void func_02006c64(void *arg0);

void func_02028b78(int visible) {
    gCardText.visible = visible;
    if (Layer_IsSubBackground(gCardText.unk5c)) {
        u32 enabled = REG_DB_DISPCNT & 0x1f00;
        int background = Layer_GetBackgroundPlaneBit(gCardText.unk5c);
        int foreground = Layer_GetBackgroundPlaneBit(gCardText.unk60);

        enabled = (enabled >> 8) & ~(background | foreground);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (enabled << 8);
    } else {
        u32 enabled = REG_DISPCNT & 0x1f00;
        int background = Layer_GetBackgroundPlaneBit(gCardText.unk5c);
        int foreground = Layer_GetBackgroundPlaneBit(gCardText.unk60);

        enabled = (enabled >> 8) & ~(background | foreground);
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (enabled << 8);
    }
    if (!gCardText.visible) {
        return;
    }
    gCardText.unk18 = -1;
    gCardText.unk1c = -1;
    Layer_SetScroll(gCardText.unk5c, 0, 0);
    MI_CpuClearFast(Layer_GetTiles(gCardText.unk5c), 0x20);
    MI_CpuClearFast(Layer_GetMap(gCardText.unk5c), 0x600);
    Layer_SetScroll(gCardText.unk60, -4, 0);
    MI_CpuClearFast(Layer_GetMap(gCardText.unk60), 0x600);
    if (Layer_IsSubBackground(gCardText.unk5c)) {
        GXS_LoadBGPltt(data_0205fc08, 0x120, 0x20);
        GXS_LoadBGPltt(data_0205fc08, 0x140, 0x20);
    } else {
        GX_LoadBGPltt(data_0205fc08, 0x120, 0x20);
        GX_LoadBGPltt(data_0205fc08, 0x140, 0x20);
    }
    {
        GraphicsLoadRequest load;
        void *file = func_02006c8c(data_020690b8, 4);

        func_0201b900(&load);
        load.file = file;
        load.layer = (u16)gCardText.unk5c;
        load.map = -1;
        load.tileOffset = 0x4700;
        load.paletteOffset = 0x1a0;
        GraphicsLoad_Run(&load);
        func_02006c64(file);
    }
    if (Wireless_HasActivity()) {
        GraphicsLoadRequest load;
        void *file = func_02006c8c(data_020690d0, 4);

        func_0201b900(&load);
        load.file = file;
        load.layer = (u16)gCardText.unk5c;
        load.map = -1;
        load.tileOffset = 0x20;
        load.paletteOffset = 0x1c0;
        GraphicsLoad_Run(&load);
        func_02006c64(file);
    }
    gCardText.unk04 = -1;
    gCardText.icon = gCardText.unk04 > 0 ? 1 : 0;
}
