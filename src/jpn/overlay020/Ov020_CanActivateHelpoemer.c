#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_card_search.h"

/* The copy must be in the Graveyard after destruction by battle, with no effect of this id
 * and copy on the player, and the other player must hold a card. */
int Ov020_CanActivateHelpoemer(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int graveIndex = Ov020_FindInGrave(effect->player, effect->copy);
    u32 player;

    if (graveIndex < 0) {
        return 0;
    }
    player = effect->player;
    if (!DUEL.players[player & 1].grave[graveIndex].battleDestructionMark) {
        return 0;
    }
    if (Ov020_SlotHasEffectValue(player, PLAYER_EFFECTS, effect->id, effect->copy) != 0) {
        return 0;
    }
    return gOv020_HandCounts[(1 - effect->player) & 1].value != 0;
}
