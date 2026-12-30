#include "game/ov020_duel.h"

extern Ov020Node *func_ov020_021bc490(int player, int slot, int effectId, int value);

int func_ov020_021bc19c(int player, int slot, int effectId, int value) {
    Ov020Node *node = func_ov020_021bc490(player, slot, effectId, value);

    return node ? node->value : -1;
}
