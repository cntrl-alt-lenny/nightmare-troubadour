#include "game/ov020_duel.h"

extern Ov020Node *func_ov020_021bc490(int player, int slot, int effectId, int value);

int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value) {
    return func_ov020_021bc490(player, slot, effectId, value) != 0;
}
