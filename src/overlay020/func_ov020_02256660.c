#include "game/scene2d.h"
#include "game/object3d.h"
#include "game/ov020_view.h"
#include "game/ov020_banner.h"
#include "nnsys/g2d.h"
#include "game/ov020_board.h"
#include "game/ov020_shared.h"
#include "game/ov020_dialog.h"
#include "game/ov020_oam.h"
#include "game/ov020_status.h"
#include "game/shared_scene.h"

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

typedef struct Unk_022835d4 Unk_022835d4;

extern Ov020SmallCardCache data_ov020_02282b80;
extern Unk_022835d4 data_ov020_022835d4;
extern OamManager data_ov020_02282b14;
extern u32 data_02067c84;
extern u32 data_02093e54;

extern void func_02005d1c(void);
extern void func_020065f8(void);
extern void func_ov020_02259348(Ov020SmallCardCache *self);
extern void func_ov020_02264160(Ov020Banner *banner);
extern void func_ov020_0225cf54(Ov020Dialog *self);
extern void func_ov020_0226a28c(Ov020_022834ac *self);
extern void func_ov020_02266fe4(Ov020BoardView *self);
extern void func_ov020_0226b620(void *self);
extern void func_ov020_0226dcf4(Ov020DuelStatus *self);
extern void func_ov020_02273c68(Unk_022835d4 *self);
extern int ScriptPlayer_Update(void);
extern void func_0200b2dc(void);
extern int func_ov020_021ba040(void);
extern void func_ov020_02263e00(Ov020Banner *banner);
extern void func_ov020_0225ad7c(Ov020Dialog *self);
extern void func_ov020_02269f5c(Ov020_022834ac *self);
extern void func_ov020_02266f90(void *board);
extern void func_ov020_0226adf0(Ov020CardInfo *self);
extern void func_ov020_0226c340(Ov020DuelStatus *self);
extern void func_ov020_0226e9c4(Ov020CardText *view);
extern void func_ov020_02273c64(void *self);
extern void func_ov020_022763f8(Ov020SpriteEffect *effects);
extern int ScriptPlayer_Draw(void);
extern void func_0200aec4(void);
extern void func_02035868(OamManager *manager);
extern int func_0202d420(void);

int func_ov020_02256660(void) {
    /* extraFrames must be non-negative. A negative count would skip the assignment to result. */
    int result;
    int i;

    if (data_ov020_02282ac8.unk84 != 0) {
        REG_DB_BG2PA_PAIR = data_ov020_02282ac8.unk84;
        REG_DB_BG2PC_PAIR = data_ov020_02282ac8.unk88;
        REG_DB_BG2X = data_ov020_02282ac8.unk8c;
        REG_DB_BG2Y = data_ov020_02282ac8.unk90;
        data_ov020_02282ac8.unk84 = 0;
    }
    if (data_ov020_02282ac8.unk94 != 0) {
        REG_DB_BG3PA_PAIR = data_ov020_02282ac8.unk94;
        REG_DB_BG3PC_PAIR = data_ov020_02282ac8.unk98;
        REG_DB_BG3X = data_ov020_02282ac8.unk9c;
        REG_DB_BG3Y = data_ov020_02282ac8.unka0;
        data_ov020_02282ac8.unk94 = 0;
    }
    for (i = 0; i <= (gSharedState.extraFrames < 4 ? gSharedState.extraFrames : 4); i++) {
        if (i > 0) {
            func_02005d1c();
            func_020065f8();
            gSharedState.frame++;
        }
        if (data_ov020_02282ac8.unkAC != 0) {
            data_ov020_02282ac8.unkAC--;
        }
        func_ov020_02259348(&data_ov020_02282b80);
        func_ov020_02264160(&data_ov020_02282eb4);
        func_ov020_0225cf54(&data_ov020_02282c80);
        func_ov020_0226a28c(&data_ov020_022834ac);
        func_ov020_02266fe4(&data_ov020_02282ec4);
        func_ov020_0226b620(&data_ov020_02283540);
        func_ov020_0226dcf4(&data_ov020_02283560);
        Ov020_UpdateCardText(&data_ov020_022835c4);
        func_ov020_02273c68(&data_ov020_022835d4);
        Ov020_UpdateSpriteEffects(data_ov020_02284280.slots);
        ScriptPlayer_Update();
        func_0200b2dc();
        result = func_ov020_021ba040();
        if (result != 0) {
            break;
        }
    }
    func_ov020_02263e00(&data_ov020_02282eb4);
    func_ov020_0225ad7c(&data_ov020_02282c80);
    func_ov020_02269f5c(&data_ov020_022834ac);
    func_ov020_02266f90(&data_ov020_02282ec4);
    func_ov020_0226adf0(&data_ov020_02283540);
    func_ov020_0226c340(&data_ov020_02283560);
    func_ov020_0226e9c4(&data_ov020_022835c4);
    func_ov020_02273c64(&data_ov020_022835d4);
    func_ov020_022763f8(data_ov020_02284280.slots);
    ScriptPlayer_Draw();
    func_0200aec4();
    NNS_G2dApplyOamManagerToHW(&data_ov020_02282b14);
    NNS_G2dApplyOamManagerToHW(&gOv020_BoardOamManager);
    func_02035868(&data_ov020_02282b14);
    func_02035868(&gOv020_BoardOamManager);
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    if (result != 0) {
        return func_0202d420() < 0x29;
    }
    return 0;
}
