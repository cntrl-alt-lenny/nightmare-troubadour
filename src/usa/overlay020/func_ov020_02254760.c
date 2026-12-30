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

extern char data_020934ac[];
extern Ov020SmallCardCache data_ov020_022807a0;

extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_ov020_0226c910(Ov020CardText *arg0);
extern void func_ov020_02273b1c(Unk_022835d4 *arg0);
extern void func_ov020_0226c5f0(Ov020DuelStatus *arg0);
extern int func_ov020_02257274(void *cache);
extern void func_ov020_02263338(Ov020Banner *banner);
extern void func_ov020_022678ec(Ov020BoardMarkers *arg0);
extern void func_ov020_02269900(Ov020CardInfo *arg0);
extern void func_ov020_022686bc(Ov020_022834ac *arg0);
extern void func_ov020_0225ffbc(Ov020Dialog *arg0);
extern void Ov020_SetCardTextView(int view);
extern void *func_02012a4c(int index);
extern void *func_02006cbc(const char *path, int mode);
extern int func_ov020_021b765c(char *script);
extern void func_02007244(void *p);
extern int func_ov020_021b76bc(void);
extern void func_ov020_0226354c(void *arg0);
extern void func_ov020_02261e70(Ov020Banner *banner, int mode, int arg2);
extern int func_ov020_02254c50(void);
extern void *func_0202d1fc(int a, int b, int c, int d);

int func_ov020_02254760(void) {
    void *script;

    Copy32(data_020934ac, &gOv020_DuelInfo, sizeof(gOv020_DuelInfo));
    data_ov020_022806e8.unkA8 = 0;
    data_ov020_022806e8.unkAC = data_ov020_022806e8.unkAC < 4 ? 4 : data_ov020_022806e8.unkAC;
    func_ov020_0226c910(&data_ov020_022811e0);
    func_ov020_02273b1c(&data_ov020_022811f0);
    Ov020_InitSpriteEffects(&data_ov020_02281e9c);
    func_ov020_0226c5f0(&data_ov020_0228117c);
    func_ov020_02257274(&data_ov020_022807a0);
    func_ov020_02263338(&data_ov020_02280ad0);
    func_ov020_022678ec(&data_ov020_02280ae0.markers);
    func_ov020_02269900(&data_ov020_0228115c);
    func_ov020_022686bc(&data_ov020_022810c8);
    func_ov020_0225ffbc(&data_ov020_022808a0);
    Ov020_SetCardTextView(0);
    data_ov020_0228117c.unk24[0] = gSharedState.duelists[0];
    data_ov020_0228117c.unk24[1] = gSharedState.duelists[1];
    if (gSharedState.duelType == 3) {
        script = func_02006cbc((const char *)func_02012a4c(gSharedState.puzzle), 4);
        func_ov020_021b765c(script);
        func_02007244(script);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, script);
    } else {
        func_ov020_021b76bc();
        if (gSharedState.duelType == 2) {
            Ov020_QueueShowCardEffect(gOv020_DuelInfo.localPlayer ^ 1, 0x169c);
            Ov020_QueueAddPlayerEffect(gOv020_DuelInfo.localPlayer ^ 1, 0x169c, 5, 0);
        }
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_ov020_0226354c(&data_ov020_02280ae0);
    func_ov020_02261e70(&data_ov020_02280ad0, 1, 0);
    func_0202d1fc(func_ov020_02254c50(), 1, 0, -1);
    gSharedState.vblanks = 0;
    return 1;
}
