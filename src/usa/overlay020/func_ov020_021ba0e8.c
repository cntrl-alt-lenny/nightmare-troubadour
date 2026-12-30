#include "../game/ov020_duel.h"

extern Ov020Node *func_ov020_021ba3dc(int player, int slot, int effectId, int value);

int func_ov020_021ba0e8(int player, int slot, int effectId, int value) {
    Ov020Node *node = func_ov020_021ba3dc(player, slot, effectId, value);

    return node ? node->value : -1;
}
