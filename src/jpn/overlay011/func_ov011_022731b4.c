#include "../game/memory.h"
#include "../game/ov011_shared.h"
#include "../game/ov011_work.h"
#include "../game/save.h"
#include "../game/shared_scene.h"
#include "game/deck_cards.h"
#include "../game/ov000_shared.h"
#include "../game/named_deck.h"
#include "../game/main_shared.h"
#include "../game/scene2d.h"

extern NamedDeck data_02095c88;
extern void Main_SetTransferPoll(int (*poll)(void));
extern void func_ov000_021b8404(void);
extern void func_ov000_021bb87c(void);
extern void func_02005adc(void);
extern u32 func_ov011_02280798(void);
extern BOOL Wireless_HasActivity(void);
extern BOOL Wireless_IsParent(void);
extern int func_020117e0(void);
extern void Scene_SetFunction(int (*scene)(void));
extern void func_ov011_02273100(void);
extern void func_02006b68(int first, int second, SceneStep start);

int func_ov011_022731b4(void) {
    u32 result;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    Main_SetTransferPoll(0);
    func_ov000_021b8404();
    func_ov000_021bb87c();
    func_02005adc();
    func_020061a0(1);
    func_020061a0(2);
    gSave.unk4_4 = data_ov011_0228dccc.unk9ec_16 == 2 ? 1 : 0;
    result = func_ov011_02280798();
    gSharedState.result = result;
    switch (data_ov011_02280f44.unkd40) {
    case 0:
        if (result != 0) {
            NamedDeck request;

            func_ov000_021bb080(&request);
            func_ov011_0227a310(&request);
            func_02011eb4(0, &request);
        } else {
            func_ov000_021bb080(&data_02095c88);
            func_ov011_0227a310(&data_02095c88);
        }
        break;
    case 1: {
        NamedDeck request;
        int isChild;

        if (Wireless_HasActivity()) {
            isChild = Wireless_IsParent() ? 0 : 1;
        } else {
            isChild = 0;
        }
        func_ov000_021bb080(&request);
        func_ov011_0227a310(&request);
        func_02011eb4(isChild, &request);
        Scene_SetFunction(func_020117e0);
        break;
    }
    case 2:
        func_ov000_021baf5c((DeckCards *)&data_02093460[0]);
        func_02006b68(0x16, 0xe, (SceneStep)func_ov011_02273100);
        break;
    }
    func_020073ac();
    return 1;
}
