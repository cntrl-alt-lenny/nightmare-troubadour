#include "../game/ov020_duel.h"

extern Ov020Node *func_ov020_021ba370(int player, int slot, int effectId);

int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId) {
    return func_ov020_021ba370(player, slot, effectId) != 0;
}
