#include "../game/script_player.h"
#include "../game/scene2d.h"
#include "../game/object3d.h"
#include "../game/ov020_view.h"

#define REG_3D_CONTROL (*(volatile unsigned short *)0x04000060)
#ifndef REG_VIEWPORT
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)
#endif

extern const u32 data_0206ec10[];
extern int Vram_ResetBgBanks(void);
extern void GX_SetBankForBG(int banks);
extern void G3X_InitMtxStack(void);
extern void G3X_SetClearColor(int colour, int alpha, short depth, int polygonId, int fog);
extern int Script_Start(Script *script);
extern int Script_GetSharedValue(int index);
extern int func_02020154(int index, int value);
extern void func_02028bb8(int arg0);

void func_ov020_0226c934(Ov020CardText *view, int visible) {
    if (visible != 0) {
        Vram_ResetBgBanks();
        GX_SetBankForBG(0x60);
        G3X_InitMtxStack();

        REG_3D_CONTROL &= 0xffffcffd;
        REG_3D_CONTROL = (REG_3D_CONTROL & ~0x3000) | 0x10;
        G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);

        REG_VIEWPORT = 0xbfff0000;
        REG_MTX_STORE = 0;

        REG_BG2CNT &= ~3;
        REG_BG2CNT = (REG_BG2CNT & 0x43) | 0xe00;
        REG_BG3CNT &= ~3;
        REG_BG3CNT = (REG_BG3CNT & 0x43) | 0xf00;

        if (view->script == 0) {
            view->script = func_0201ef88(data_0206ec10);
        }
        Script_Start(view->script);
        func_02020154(0, Script_GetSharedValue(0) | 4);
    } else {
        if (view->script != 0) {
            func_0201ee14(view->script);
            view->script = 0;
        }
        func_02020154(0, Script_GetSharedValue(0) & ~4);
    }
    func_02028bb8(visible);
}
