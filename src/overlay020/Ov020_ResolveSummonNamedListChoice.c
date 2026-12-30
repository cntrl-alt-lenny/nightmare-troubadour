#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSummonNamedListChoice(Ov020Effect *effect, Ov020Effect *context) {
    int player = effect->player ^ effect->swapPlayer;
    int summonFlags;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(player, effect->id, Ov020_GetCardListArgument(effect)) == 0) {
            Ov020_ShowPrompt(effect->player, 0x122);
            return 0x7d;
        }
        Ov020_ShowPrompt(effect->player, 0x11d);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(player, 6, effect->id, Ov020_GetCardListArgument(effect));
        return 0x7e;
    case 0x7e:
        gOv020_Chain.resolveValue = Ov020_FindFreeMonsterZone(player);
        summonFlags = 0;
        switch (effect->id) {
        case 0x10e4:
            if (Ov020_GetChosenListCard()->id == 0xfe5) {
                summonFlags = 1;
            }
            break;
        case 0x1642:
        case 0x167d:
        case 0x1817:
            summonFlags = 1;
            break;
        }
        Ov020_StartSpecialSummonAskPosition(player, Ov020_GetChosenListCard(), 1, (u16)summonFlags | (effect->id << 16));
        return 0x78;
    case 0x7d:
        Ov020_QueueSetHandOpen(effect->player, 1);
        return 0x7c;
    case 0x7c:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueSetHandOpen(effect->player, 0);
        return 0x78;
    case 0x78:
        Ov020_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
