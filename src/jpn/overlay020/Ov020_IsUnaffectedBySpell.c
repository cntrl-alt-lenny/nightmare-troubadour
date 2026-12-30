#include "../game/ov020_effect.h"

int Ov020_IsUnaffectedBySpell(int player, int slot, int opposingEffect) {
    return ((opposingEffect + 1) & func_ov020_021be250(player, slot)) > 0;
}
