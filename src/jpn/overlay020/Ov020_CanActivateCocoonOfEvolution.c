#include "../game/ov020_slot_stats.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CountFreeMonsterZones(int player);

int Ov020_CanActivateCocoonOfEvolution(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if ((Ov020_GetSlot(effect->player, 11)->flags >> 17) & 1) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    return Ov020_HasSpellZoneForCard(effect->player, effect->id) != 0;
}
