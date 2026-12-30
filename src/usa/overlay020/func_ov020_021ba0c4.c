#include "../game/ov020_duel.h"

extern Ov020Node *func_ov020_021ba370(int player, int slot, int effectId);

int func_ov020_021ba0c4(int player, int slot, int effectId) {
    Ov020Node *node = func_ov020_021ba370(player, slot, effectId);

    return node ? node->value : -1;
}
