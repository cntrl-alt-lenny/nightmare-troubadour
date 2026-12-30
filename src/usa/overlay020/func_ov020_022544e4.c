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

extern Ov020SmallCardCache data_ov020_022807a0;
extern OamManager data_ov020_02280734;
extern u32 data_02067044;
extern u32 data_02092594;

extern void func_02005c44(void);
extern void func_02006520(void);
extern void func_ov020_0225717c(Ov020SmallCardCache *self);
extern void func_ov020_02261df4(Ov020Banner *banner);
extern void func_ov020_0225ac50(Ov020Dialog *self);
extern void func_ov020_02267f20(Ov020_022834ac *self);
extern void func_ov020_02264c78(Ov020BoardView *self);
extern void func_ov020_022692b4(void *self);
extern void func_ov020_0226b984(Ov020DuelStatus *self);
extern void func_ov020_022718f4(Unk_022835d4 *self);
extern int ScriptPlayer_Update(void);
extern void func_0200b150(void);
extern int func_ov020_021b7fa0(void);
extern void func_ov020_02261ae8(Ov020Banner *banner);
extern void func_ov020_02258bb0(Ov020Dialog *self);
extern void func_ov020_02267bf0(Ov020_022834ac *self);
extern void func_ov020_02264c24(void *board);
extern void func_ov020_02268a84(Ov020CardInfo *self);
extern void func_ov020_02269fd4(Ov020DuelStatus *self);
extern void func_ov020_0226c650(Ov020CardText *view);
extern void func_ov020_022718f0(void *self);
extern void func_ov020_02274068(Ov020SpriteEffect *effects);
extern int ScriptPlayer_Draw(void);
extern void func_0200ad3c(void);
extern void func_020337ec(OamManager *manager);
extern int func_0202d138(void);

int func_ov020_022544e4(void) {
    /* extraFrames must be non-negative. A negative count would skip the assignment to result. */
    int result;
    int i;

    if (data_ov020_022806e8.unk84 != 0) {
        REG_DB_BG2PA_PAIR = data_ov020_022806e8.unk84;
        REG_DB_BG2PC_PAIR = data_ov020_022806e8.unk88;
        REG_DB_BG2X = data_ov020_022806e8.unk8c;
        REG_DB_BG2Y = data_ov020_022806e8.unk90;
        data_ov020_022806e8.unk84 = 0;
    }
    if (data_ov020_022806e8.unk94 != 0) {
        REG_DB_BG3PA_PAIR = data_ov020_022806e8.unk94;
        REG_DB_BG3PC_PAIR = data_ov020_022806e8.unk98;
        REG_DB_BG3X = data_ov020_022806e8.unk9c;
        REG_DB_BG3Y = data_ov020_022806e8.unka0;
        data_ov020_022806e8.unk94 = 0;
    }
    for (i = 0; i <= (gSharedState.extraFrames < 4 ? gSharedState.extraFrames : 4); i++) {
        if (i > 0) {
            func_02005c44();
            func_02006520();
            gSharedState.frame++;
        }
        if (data_ov020_022806e8.unkAC != 0) {
            data_ov020_022806e8.unkAC--;
        }
        func_ov020_0225717c(&data_ov020_022807a0);
        func_ov020_02261df4(&data_ov020_02280ad0);
        func_ov020_0225ac50(&data_ov020_022808a0);
        func_ov020_02267f20(&data_ov020_022810c8);
        func_ov020_02264c78(&data_ov020_02280ae0);
        func_ov020_022692b4(&data_ov020_0228115c);
        func_ov020_0226b984(&data_ov020_0228117c);
        Ov020_UpdateCardText(&data_ov020_022811e0);
        func_ov020_022718f4(&data_ov020_022811f0);
        Ov020_UpdateSpriteEffects(data_ov020_02281e9c.slots);
        ScriptPlayer_Update();
        func_0200b150();
        result = func_ov020_021b7fa0();
        if (result != 0) {
            break;
        }
    }
    func_ov020_02261ae8(&data_ov020_02280ad0);
    func_ov020_02258bb0(&data_ov020_022808a0);
    func_ov020_02267bf0(&data_ov020_022810c8);
    func_ov020_02264c24(&data_ov020_02280ae0);
    func_ov020_02268a84(&data_ov020_0228115c);
    func_ov020_02269fd4(&data_ov020_0228117c);
    func_ov020_0226c650(&data_ov020_022811e0);
    func_ov020_022718f0(&data_ov020_022811f0);
    func_ov020_02274068(data_ov020_02281e9c.slots);
    ScriptPlayer_Draw();
    func_0200ad3c();
    NNS_G2dApplyOamManagerToHW(&data_ov020_02280734);
    NNS_G2dApplyOamManagerToHW(&gOv020_BoardOamManager);
    func_020337ec(&data_ov020_02280734);
    func_020337ec(&gOv020_BoardOamManager);
    REG_SWAP_BUFFERS = (data_02067044 << 1) | data_02092594;
    if (result != 0) {
        return func_0202d138() < 0x29;
    }
    return 0;
}
