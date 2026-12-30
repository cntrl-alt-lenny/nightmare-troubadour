#include "../game/ov020_duel.h"

extern Ov020Node *func_ov020_021ba310(int player, int slot, int effectId);

int Ov020_GetSlotEffectValue(int player, int slot, int effectId) {
    Ov020Node *node = func_ov020_021ba310(player, slot, effectId);

    return node ? node->value : -1;
}
