#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateSilentMagicianLV4(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                              Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (effect->event == 0x19) {
        return Ov020_GetSlotSpellCounterCount(effect->player, effect->slot) < 5;
    }
    if (Ov020_SlotHasCurrentTurnEffect(effect->player, effect->slot, effect->id) == 0) {
        return 0;
    }
    if (Ov020_GetSlotSpellCounterCount(effect->player, effect->slot) < 5) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x1332) != 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (gOv020_Duel_DeckCount[effect->player & 1].value == 0 &&
        Ov020_CountListableCards(effect->player, effect->id, Ov020_GetCardListArgument(effect)) == 0) {
        return 0;
    }
    return 1;
}
