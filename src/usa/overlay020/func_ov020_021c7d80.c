#include "../game/ov020_player.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_021c7d80(int player) {
    if ((Ov020_GetSlot(player, 11)->flags >> 21) & 1) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x147f) != 0) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x12b1) != 0) {
        return 0;
    }
    if (Ov020_SlotHasCurrentTurnEffect(player, 11, 0x15ad) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffectValue(player, 11, 0x1679, 1) == 0;
}
