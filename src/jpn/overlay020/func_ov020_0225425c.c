#include "../game/scene2d.h"
#include "../game/object3d.h"
#include "../game/ov020_view.h"
#include "../game/ov020_banner.h"
#include "nnsys/g2d.h"
#include "../game/ov020_board.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_dialog.h"
#include "../game/ov020_oam.h"
#include "../game/ov020_status.h"
#include "../game/shared_scene.h"

#ifndef REG_SWAP_BUFFERS
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#endif
#ifndef REG_DB_BG2PA_PAIR
/* Each word writes two coefficients, PA with PB and PC with PD. */
#define REG_DB_BG2PA_PAIR (*(volatile u32 *)0x04001020)
#define REG_DB_BG2PC_PAIR (*(volatile u32 *)0x04001024)
#define REG_DB_BG2X (*(volatile u32 *)0x04001028)
#define REG_DB_BG2Y (*(volatile u32 *)0x0400102c)
#define REG_DB_BG3PA_PAIR (*(volatile u32 *)0x04001030)
#define REG_DB_BG3PC_PAIR (*(volatile u32 *)0x04001034)
#define REG_DB_BG3X (*(volatile u32 *)0x04001038)
#define REG_DB_BG3Y (*(volatile u32 *)0x0400103c)
#endif

extern Ov020SmallCardCache data_ov020_02280500;
extern OamManager data_ov020_02280494;
extern u32 data_02067004;
extern u32 data_02092534;

extern void func_02005c14(void);
extern void func_020064f0(void);
extern void func_ov020_02256ef4(Ov020SmallCardCache *self);
extern void func_ov020_02261b60(Ov020Banner *banner);
extern void func_ov020_0225a9c8(Ov020Dialog *self);
extern void func_ov020_02267c8c(Ov020_022834ac *self);
extern void func_ov020_022649e4(Ov020BoardView *self);
extern void func_ov020_02269020(void *self);
extern void func_ov020_0226b6f0(Ov020DuelStatus *self);
extern void func_ov020_02271660(Unk_022835d4 *self);
extern int ScriptPlayer_Update(void);
extern void func_0200b11c(void);
extern int func_ov020_021b7ea0(void);
extern void func_ov020_02261854(Ov020Banner *banner);
extern void func_ov020_02258928(Ov020Dialog *self);
extern void func_ov020_0226795c(Ov020_022834ac *self);
extern void func_ov020_02264990(void *board);
extern void func_ov020_022687f0(Ov020CardInfo *self);
extern void func_ov020_02269d40(Ov020DuelStatus *self);
extern void func_ov020_0226c3bc(Ov020CardText *view);
extern void func_ov020_0227165c(void *self);
extern void func_ov020_02273dd4(Ov020SpriteEffect *effects);
extern int ScriptPlayer_Draw(void);
extern void func_0200ad08(void);
extern void func_020337ac(OamManager *manager);
extern int func_0202d0f8(void);

int func_ov020_0225425c(void) {
    /* extraFrames must be non-negative. A negative count would skip the assignment to result. */
    int result;
    int i;

    if (data_ov020_02280448.unk84 != 0) {
        REG_DB_BG2PA_PAIR = data_ov020_02280448.unk84;
        REG_DB_BG2PC_PAIR = data_ov020_02280448.unk88;
        REG_DB_BG2X = data_ov020_02280448.unk8c;
        REG_DB_BG2Y = data_ov020_02280448.unk90;
        data_ov020_02280448.unk84 = 0;
    }
    if (data_ov020_02280448.unk94 != 0) {
        REG_DB_BG3PA_PAIR = data_ov020_02280448.unk94;
        REG_DB_BG3PC_PAIR = data_ov020_02280448.unk98;
        REG_DB_BG3X = data_ov020_02280448.unk9c;
        REG_DB_BG3Y = data_ov020_02280448.unka0;
        data_ov020_02280448.unk94 = 0;
    }
    for (i = 0; i <= (gSharedState.extraFrames < 4 ? gSharedState.extraFrames : 4); i++) {
        if (i > 0) {
            func_02005c14();
            func_020064f0();
            gSharedState.frame++;
        }
        if (data_ov020_02280448.unkAC != 0) {
            data_ov020_02280448.unkAC--;
        }
        func_ov020_02256ef4(&data_ov020_02280500);
        func_ov020_02261b60(&data_ov020_02280830);
        func_ov020_0225a9c8(&data_ov020_02280600);
        func_ov020_02267c8c(&data_ov020_02280e28);
        func_ov020_022649e4(&data_ov020_02280840);
        func_ov020_02269020(&data_ov020_02280ebc);
        func_ov020_0226b6f0(&data_ov020_02280edc);
        Ov020_UpdateCardText(&data_ov020_02280f40);
        func_ov020_02271660(&data_ov020_02280f50);
        Ov020_UpdateSpriteEffects(data_ov020_02281bfc.slots);
        ScriptPlayer_Update();
        func_0200b11c();
        result = func_ov020_021b7ea0();
        if (result != 0) {
            break;
        }
    }
    func_ov020_02261854(&data_ov020_02280830);
    func_ov020_02258928(&data_ov020_02280600);
    func_ov020_0226795c(&data_ov020_02280e28);
    func_ov020_02264990(&data_ov020_02280840);
    func_ov020_022687f0(&data_ov020_02280ebc);
    func_ov020_02269d40(&data_ov020_02280edc);
    func_ov020_0226c3bc(&data_ov020_02280f40);
    func_ov020_0227165c(&data_ov020_02280f50);
    func_ov020_02273dd4(data_ov020_02281bfc.slots);
    ScriptPlayer_Draw();
    func_0200ad08();
    NNS_G2dApplyOamManagerToHW(&data_ov020_02280494);
    NNS_G2dApplyOamManagerToHW(&gOv020_BoardOamManager);
    func_020337ac(&data_ov020_02280494);
    func_020337ac(&gOv020_BoardOamManager);
    REG_SWAP_BUFFERS = (data_02067004 << 1) | data_02092534;
    if (result != 0) {
        return func_0202d0f8() < 0x29;
    }
    return 0;
}
