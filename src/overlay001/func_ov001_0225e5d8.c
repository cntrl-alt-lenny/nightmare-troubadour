#include "game/shared_scene.h"
#include "game/named_deck.h"
#include "game/ov001_shared.h"
#include "game/scene2d.h"

extern Ov001_022613a4 data_ov001_0226d524;
extern Ov001_022613a4 data_ov001_0226d530;
extern char data_02094d54[];
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_ov001_022613a4(Ov001_022613a4 *texture);
extern void Main_SetTransferPoll(int (*poll)(void));
extern void func_ov000_021ba5b0(void);
extern void func_020062a8(int);
extern void func_020074b8(void);
extern char *strcpy(char *dst, const char *src);
extern int func_02007aa4(int group, int index, NamedDeck *request);
extern int func_02012158(DeckCards *deck);
extern void func_020120bc(int player, const NamedDeck *source);
extern int func_020091c8(void);
extern void Scene_SetFunction(int (*scene)(void));
extern void func_02006c74(int first, int second, SceneStep start);
extern int func_0201e4f8(void);
extern int func_ov001_0225e2c0(void);

int func_ov001_0225e5d8(void) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    Ov001DeckSlot *entry;
    NamedDeck request;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_ov001_022613a4(&data_ov001_0226d524);
    func_ov001_022613a4(&data_ov001_0226d530);
    Main_SetTransferPoll(0);
    func_ov000_021ba5b0();
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    switch (work->unk0) {
    case 0:
        if (work->unka380 != 0) {
            entry = &work->unk19C[work->unka370 - 1][work->unkbe84];
            gSharedState.result = 2;
            gSharedState.deckNameLanguages[1] = entry->recipe.language;
            strcpy(data_02094d54, entry->recipe.name);
            gSharedState.step += 2;
            return 0;
        }
        break;
    case 2:
        if (work->unkc != 0) {
            func_02007aa4(work->unka370 - 1, work->unkbe84, &request);
            func_02012158(&request.deck);
            func_020120bc(0, &request);
            if (func_020091c8() != 0) {
                Scene_SetFunction(func_0201e4f8);
                return 0;
            }
        }
        break;
    case 3:
        if (work->unkc != 0) {
            gSharedState.result = work->unkbe84;
        } else {
            gSharedState.result = -1;
        }
        func_02006c74(0x16, 0xe, func_ov001_0225e2c0);
        return 0;
    case 4:
        func_02006c74(0x16, 0xe, func_ov001_0225e2c0);
        return 0;
    }
    return 1;
}
