#include "game/main_shared.h"
#include "game/ov020_banner.h"
#include "game/ov020_board.h"
#include "game/ov020_shared.h"
#include "game/ov020_status.h"
#include "game/ov020_view.h"
#include "game/shared_scene.h"

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)

typedef struct {
    int unk0;
    int localPlayer;
    char pad8[0x1ec - 8];
} Ov020DuelInfo;

typedef struct Unk_022835d4 Unk_022835d4;
typedef struct Unk_02282b80 Unk_02282b80;
typedef struct Unk_02282ec4 Unk_02282ec4;
typedef struct Unk_02283540 Unk_02283540;
typedef struct Unk_02282c80 Unk_02282c80;

extern char data_02094d6c[];
extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020_02282ac8 data_ov020_02282ac8;
extern Ov020CardText data_ov020_022835c4;
extern Unk_022835d4 data_ov020_022835d4;
extern Ov020SpriteEffect data_ov020_02284280;
extern Ov020StatusPanel data_ov020_02283560;
extern Unk_02282b80 data_ov020_02282b80;
extern Ov020Banner data_ov020_02282eb4;
extern Unk_02282ec4 data_ov020_02282ec4;
extern Unk_02283540 data_ov020_02283540;
extern Ov020_022834ac data_ov020_022834ac;
extern Unk_02282c80 data_ov020_02282c80;
extern HeapInfo data_02096f64;

extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_ov020_0226ec84(Ov020CardText *arg0);
extern void func_ov020_02275e90(Unk_022835d4 *arg0);
extern void func_ov020_02276440(Ov020SpriteEffect *arg0);
extern void func_ov020_0226e964(Ov020StatusPanel *arg0);
extern void func_ov020_02259440(Unk_02282b80 *arg0);
extern void func_ov020_022656a4(Ov020Banner *banner);
extern void func_ov020_02269c58(Unk_02282ec4 *arg0);
extern void func_ov020_0226bc6c(Unk_02283540 *arg0);
extern void func_ov020_0226aa28(Ov020_022834ac *arg0);
extern void func_ov020_022622d4(Unk_02282c80 *arg0);
extern void *func_02012c0c(int index);
extern void *func_02006d98(const char *path, int mode);
extern int func_ov020_021b96fc(char *script);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);
extern int func_ov020_021b975c(void);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_ov020_022658b8(void *arg0);
extern void func_ov020_022641dc(Ov020Banner *banner, int mode, int arg2);
extern int func_ov020_02256dcc(void);
extern void func_0202d7fc(int a, int b, int c, int d);

int func_ov020_022568dc(void) {
    void *script;

    Copy32(data_02094d6c, &gOv020_DuelInfo, sizeof(gOv020_DuelInfo));
    data_ov020_02282ac8.unkA8 = 0;
    data_ov020_02282ac8.unkAC = data_ov020_02282ac8.unkAC < 4 ? 4 : data_ov020_02282ac8.unkAC;
    func_ov020_0226ec84(&data_ov020_022835c4);
    func_ov020_02275e90(&data_ov020_022835d4);
    func_ov020_02276440(&data_ov020_02284280);
    func_ov020_0226e964(&data_ov020_02283560);
    func_ov020_02259440(&data_ov020_02282b80);
    func_ov020_022656a4(&data_ov020_02282eb4);
    func_ov020_02269c58(&data_ov020_02282ec4);
    func_ov020_0226bc6c(&data_ov020_02283540);
    func_ov020_0226aa28(&data_ov020_022834ac);
    func_ov020_022622d4(&data_ov020_02282c80);
    Ov020_SetCardTextView(0);
    data_ov020_02283560.lifePoints[0] = gSharedState.gamesWon[1];
    data_ov020_02283560.lifePoints[1] = gSharedState.duelResult;
    if (gSharedState.part == 3) {
        script = func_02006d98((const char *)func_02012c0c(gSharedState.unkb74), 4);
        func_ov020_021b96fc(script);
        func_02007320(script);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)script);
    } else {
        func_ov020_021b975c();
        if (gSharedState.part == 2) {
            Ov020_QueueShowCardEffect(gOv020_DuelInfo.localPlayer ^ 1, 0x169c);
            Ov020_QueueAddPlayerEffect(gOv020_DuelInfo.localPlayer ^ 1, 0x169c, 5, 0);
        }
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_ov020_022658b8(&data_ov020_02282ec4);
    func_ov020_022641dc(&data_ov020_02282eb4, 1, 0);
    func_0202d7fc(func_ov020_02256dcc(), 1, 0, -1);
    gSharedState.creditsByPassword = 0;
    return 1;
}
