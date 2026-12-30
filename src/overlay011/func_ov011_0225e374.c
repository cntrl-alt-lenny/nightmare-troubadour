#include "game/memory.h"
#include "game/ov011_shared.h"
#include "game/ov011_work.h"
#include "game/save.h"
#include "game/shared_scene.h"
#include "game/deck_cards.h"
#include "game/ov000_shared.h"
#include "game/named_deck.h"
#include "game/main_shared.h"
#include "game/scene2d.h"

extern NamedDeck data_020975a8;
extern Main_02094d80 data_02094d80[2];
extern void Main_SetTransferPoll(int (*poll)(void));
extern void func_ov000_021ba5b0(void);
extern void func_ov000_021bda24(void);
extern void func_02005be4(void);
extern u32 func_ov011_0226bb24(void);
extern void func_020120bc(int player, const NamedDeck *source);
extern BOOL Wireless_HasActivity(void);
extern BOOL Wireless_IsParent(void);
extern int func_020119d4(void);
extern void Scene_SetFunction(int (*scene)(void));
extern void func_ov011_0225e2c0(void);
extern void func_02006c74(int first, int second, SceneStep start);

int func_ov011_0225e374(void) {
    u32 result;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    Main_SetTransferPoll(0);
    func_ov000_021ba5b0();
    func_ov000_021bda24();
    func_02005be4();
    func_020062a8(1);
    func_020062a8(2);
    gSave.unk4_4 = data_ov011_0227906c.unk9ec_16 == 2 ? 1 : 0;
    result = func_ov011_0226bb24();
    gSharedState.result = result;
    switch (data_ov011_0226c2e4.unkd40) {
    case 0:
        if (result != 0) {
            NamedDeck request;

            func_ov000_021bd22c(&request);
            func_ov011_022654d0(&request);
            func_020120bc(0, &request);
        } else {
            func_ov000_021bd22c(&data_020975a8);
            func_ov011_022654d0(&data_020975a8);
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
        func_ov000_021bd22c(&request);
        func_ov011_022654d0(&request);
        func_020120bc(isChild, &request);
        Scene_SetFunction(func_020119d4);
        break;
    }
    case 2:
        func_ov000_021bd108((DeckCards *)&data_02094d80[0]);
        func_02006c74(0x16, 0xe, (SceneStep)func_ov011_0225e2c0);
        break;
    }
    func_020074b8();
    return 1;
}
