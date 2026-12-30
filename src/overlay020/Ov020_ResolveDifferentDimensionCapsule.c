#include "game/ov020_list_actions.h"
#include "game/ov020_prompt.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_player.h"

extern void func_ov020_021dbb04(int player, int copy, int flags);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveDifferentDimensionCapsule(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int copy;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            effect->sendToGrave = 1;
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x5e);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        copy = Ov020_GetChosenListCard()->player + Ov020_GetChosenListCard()->index * 2;
        func_ov020_021dbb04(effect->player, copy, 0x80);
        if (effect->copy == Ov020_GetSlot(effect->player, effect->slot)->card.player
                        + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
            Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, copy);
        }
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
