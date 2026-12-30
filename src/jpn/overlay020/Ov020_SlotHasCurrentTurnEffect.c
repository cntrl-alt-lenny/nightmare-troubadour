#include "../game/ov020_duel.h"

extern Ov020Node *func_ov020_021ba22c(int player, int slot, int effectId);

int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId) {
    return func_ov020_021ba22c(player, slot, effectId) != 0;
}
