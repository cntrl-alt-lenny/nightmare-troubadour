#include "../game/ov020_slot_effects.h"
#include "../game/scene2d.h"
#include "../game/main_shared.h"
#include "../game/ov020_view.h"
#include "../game/ov020_banner.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_board.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_dialog.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_status.h"
#include "../game/shared_scene.h"
#include <nnsys/fnd_heap.h>

extern char data_0209344c[];
extern Ov020SmallCardCache data_ov020_02280500;

extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_ov020_0226c67c(Ov020CardText *arg0);
extern void func_ov020_02273888(Unk_022835d4 *arg0);
extern void func_ov020_0226c35c(Ov020DuelStatus *arg0);
extern int func_ov020_02256fec(void *cache);
extern void func_ov020_022630a4(Ov020Banner *banner);
extern void func_ov020_02267658(Ov020BoardMarkers *arg0);
extern void func_ov020_0226966c(Ov020CardInfo *arg0);
extern void func_ov020_02268428(Ov020_022834ac *arg0);
extern void func_ov020_0225fd28(Ov020Dialog *arg0);
extern void Ov020_SetCardTextView(int view);
extern void *func_02012a04(int index);
extern void *func_02006c8c(const char *path, int mode);
extern int func_ov020_021b755c(char *script);
extern void func_02007214(void *p);
extern int func_ov020_021b75bc(void);
extern void func_ov020_022632b8(void *arg0);
extern void func_ov020_02261bdc(Ov020Banner *banner, int mode, int arg2);
extern int func_ov020_022549c8(void);
extern void *func_0202d1bc(int a, int b, int c, int d);

int func_ov020_022544d8(void) {
    void *script;

    Copy32(data_0209344c, &gOv020_DuelInfo, sizeof(gOv020_DuelInfo));
    data_ov020_02280448.unkA8 = 0;
    data_ov020_02280448.unkAC = data_ov020_02280448.unkAC < 4 ? 4 : data_ov020_02280448.unkAC;
    func_ov020_0226c67c(&data_ov020_02280f40);
    func_ov020_02273888(&data_ov020_02280f50);
    Ov020_InitSpriteEffects(&data_ov020_02281bfc);
    func_ov020_0226c35c(&data_ov020_02280edc);
    func_ov020_02256fec(&data_ov020_02280500);
    func_ov020_022630a4(&data_ov020_02280830);
    func_ov020_02267658(&data_ov020_02280840.markers);
    func_ov020_0226966c(&data_ov020_02280ebc);
    func_ov020_02268428(&data_ov020_02280e28);
    func_ov020_0225fd28(&data_ov020_02280600);
    Ov020_SetCardTextView(0);
    data_ov020_02280edc.unk24[0] = gSharedState.duelists[0];
    data_ov020_02280edc.unk24[1] = gSharedState.duelists[1];
    if (gSharedState.duelType == 3) {
        script = func_02006c8c((const char *)func_02012a04(gSharedState.puzzle), 4);
        func_ov020_021b755c(script);
        func_02007214(script);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, script);
    } else {
        func_ov020_021b75bc();
        if (gSharedState.duelType == 2) {
            Ov020_QueueShowCardEffect(gOv020_DuelInfo.localPlayer ^ 1, 0x169c);
            Ov020_QueueAddPlayerEffect(gOv020_DuelInfo.localPlayer ^ 1, 0x169c, 5, 0);
        }
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_ov020_022632b8(&data_ov020_02280840);
    func_ov020_02261bdc(&data_ov020_02280830, 1, 0);
    func_0202d1bc(func_ov020_022549c8(), 1, 0, -1);
    gSharedState.vblanks = 0;
    return 1;
}
