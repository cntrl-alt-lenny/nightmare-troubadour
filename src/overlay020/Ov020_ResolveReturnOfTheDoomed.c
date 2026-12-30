#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_piles.h"
#include "game/ov020_turn_view.h"

extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov020_ShowPrompt(int player, int text);

int Ov020_ResolveReturnOfTheDoomed(Ov020Effect *effect) {
    if (data_ov020_0228204c.phase != 5) {
        if (effect->effectNegated) {
            return 0;
        }
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x4d);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player, Ov020_GetChosenListCard());
        return 0x78;
    default:
        return 0;
    }
}
