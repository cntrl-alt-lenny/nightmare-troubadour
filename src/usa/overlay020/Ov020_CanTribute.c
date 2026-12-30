#include "../game/ov020_player.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int Ov020_CanTribute(int tributingPlayer, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    if (tributingPlayer != player) {
        if (Ov020_SlotHasEffectValue(player, slot, 0x13eb, tributingPlayer) == 0) {
            return 0;
        }
    }
    if (Ov020_SlotHasEffect(player, slot, 0x16a4) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffect(player, slot, 0x12d1) == 0;
}
