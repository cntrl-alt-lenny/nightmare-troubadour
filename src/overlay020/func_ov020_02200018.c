#include "game/ov020_chain_state.h"
#include "game/ov020_list.h"
#include "game/ov020_list_actions.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02200018(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
            return 0x7f;
        }
        Ov020_ShowPrompt(effect->player, 0xd);
        return 0x7b;
    case 0x7f:
        if (effect->id == 0x136a || effect->id == 0x14dd) {
            gOv020_CardList.chosen = 0;
        } else {
            Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        }
        return 0x7c;
    case 0x7c:
        switch (effect->id) {
        case 0x14dd:
        case 0x152f:
        case 0x17e5:
        case 0x17e6:
            Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetChosenListCard(), 1, 0);
            break;
        case 0x136a:
            func_ov020_02241118(effect->player, Ov020_GetChosenListCard(), 0, 1, 0);
            break;
        default:
            func_ov020_02241118(effect->player, Ov020_GetChosenListCard(), 1, 0, 0);
            break;
        }
        return 0x78;
    case 0x7b:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x78;
    case 0x78:
        Ov020_QueueDeckShuffle(effect->player);
        return 0x64;
    }
    return 0;
}
