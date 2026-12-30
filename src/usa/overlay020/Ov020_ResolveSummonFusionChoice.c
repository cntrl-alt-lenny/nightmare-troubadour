#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);

int Ov020_ResolveSummonFusionChoice(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, Ov020_GetCardListArgument(effect)) == 0) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x1a);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, Ov020_GetCardListArgument(effect));
        return 0x7e;
    case 0x7e:
        func_ov020_0223efb8(effect->player, Ov020_GetChosenListCard(), 1, 0, 0);
        return 0;
    default:
        return 0;
    }
}
