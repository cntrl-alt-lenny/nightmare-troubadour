#include "game/ov020_areas.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_summon.h"

/* Try each fitting monster, starting with the turn player. Immunity can block the move. */
int Ov020_ResolveEarthquake(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player;
    int slot;
    int i;

    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov020_TryChangePosition(effect, player, slot, 0, 1);
            }
        }
    }
    return 0;
}
