#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_player.h"

extern int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveReturnSelfAndSummonFirstChoice(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2 +
                Ov020_GetSlot(effect->player, effect->slot)->card.player) {
            return 0;
        }
        if (func_ov020_0222b798(effect, previous) == 0) {
            return 0;
        }
        Ov020_ReturnSlotToDeck(effect, effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        Ov020_CountListableCards(effect->player, effect->id, 0);
        Ov020_SetChosenListIndex(0);
        Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetChosenListCard(), 1, 0);
        return 0;
    }
    return 0;
}
