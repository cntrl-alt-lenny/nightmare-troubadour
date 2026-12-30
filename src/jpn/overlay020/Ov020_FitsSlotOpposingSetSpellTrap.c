#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_slot_stats.h"

/* An opposing face-down card outside the monster zones, or a face-down Trap Monster in one. */
int Ov020_FitsSlotOpposingSetSpellTrap(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0)
        return 0;
    if (player == effect->player)
        return 0;
    if (slot < MONSTER_SLOTS) {
        if (Ov020_IsTrapMonster(player, slot) == 0)
            return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0)
        return 0;
    return 1;
}
