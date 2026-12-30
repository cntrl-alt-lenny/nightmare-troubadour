#include "game/ov020_duel.h"

extern Ov020Node *func_ov020_021bc508(int player, int slot, int effectId);

int Ov020_SlotHasEffect(int player, int slot, int effectId) {
    return func_ov020_021bc508(player, slot, effectId) != 0;
}
