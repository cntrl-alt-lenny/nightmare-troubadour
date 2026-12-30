#include "game/ov020_duel.h"

extern Ov020Node *func_ov020_021bc424(int player, int slot, int effectId);

int func_ov020_021bc178(int player, int slot, int effectId) {
    Ov020Node *node = func_ov020_021bc424(player, slot, effectId);

    return node ? node->value : -1;
}
