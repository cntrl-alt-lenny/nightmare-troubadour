#include "../game/ov020_duel.h"

Ov020Slot *Ov020_GetSlot(int player, int slot) {
    return &gOv020_Duel.players[player & 1].slots[slot];
}
