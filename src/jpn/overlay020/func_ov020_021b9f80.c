#include "../game/ov020_duel.h"

extern Ov020Node *func_ov020_021ba22c(int player, int slot, int effectId);

int func_ov020_021b9f80(int player, int slot, int effectId) {
    Ov020Node *node = func_ov020_021ba22c(player, slot, effectId);

    return node ? node->value : -1;
}
