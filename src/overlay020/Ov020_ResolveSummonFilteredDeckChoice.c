#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSummonFilteredDeckChoice(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, Ov020_GetCardListArgument(effect)) == 0) {
            Ov020_ShowPrompt(effect->player, 0xd);
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x30);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, Ov020_GetCardListArgument(effect));
        return 0x7e;
    case 0x7e:
        Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetChosenListCard(), 1, 0);
        return 0x7d;
    case 0x7d:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
