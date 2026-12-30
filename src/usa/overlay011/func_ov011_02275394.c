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

extern NamedDeck data_02095ce8;
extern void Main_SetTransferPoll(int (*poll)(void));
extern void func_ov000_021b8504(void);
extern void func_ov000_021bb978(void);
extern void func_02005b0c(void);
extern u32 func_ov011_02282978(void);
extern BOOL Wireless_HasActivity(void);
extern BOOL Wireless_IsParent(void);
extern int func_02011820(void);
extern void Scene_SetFunction(int (*scene)(void));
extern void func_ov011_022752e0(void);
extern void func_02006b98(int first, int second, SceneStep start);

int func_ov011_02275394(void) {
    u32 result;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    Main_SetTransferPoll(0);
    func_ov000_021b8504();
    func_ov000_021bb978();
    func_02005b0c();
    func_020061d0(1);
    func_020061d0(2);
    gSave.unk4_4 = data_ov011_0228feac.unk9ec_16 == 2 ? 1 : 0;
    result = func_ov011_02282978();
    gSharedState.result = result;
    switch (data_ov011_02283124.unkd40) {
    case 0:
        if (result != 0) {
            NamedDeck request;

            func_ov000_021bb180(&request);
            func_ov011_0227c4f0(&request);
            func_02011efc(0, &request);
        } else {
            func_ov000_021bb180(&data_02095ce8);
            func_ov011_0227c4f0(&data_02095ce8);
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
        func_ov000_021bb180(&request);
        func_ov011_0227c4f0(&request);
        func_02011efc(isChild, &request);
        Scene_SetFunction(func_02011820);
        break;
    }
    case 2:
        func_ov000_021bb05c((DeckCards *)&data_020934c0[0]);
        func_02006b98(0x16, 0xe, (SceneStep)func_ov011_022752e0);
        break;
    }
    func_020073dc();
    return 1;
}
