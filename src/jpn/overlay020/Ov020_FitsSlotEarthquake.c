/* Ov020_FitsSlotEarthquake: is this an active card in a monster slot whose value is not set and which
 * Ov020_IsSlotUnaffectedByEffect does not rule out? */
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotEarthquake(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) return 0;
    if (Ov020_GetSlot(player, slot)->card.id == 0) return 0;
    if (Ov020_GetSlot(player, slot)->faceUp == 0) return 0;
    if (Ov020_GetSlot(player, slot)->battlePosition != 0) return 0;
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
