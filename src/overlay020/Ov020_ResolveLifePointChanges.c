#include "game/ov020_effect_steps.h"
#include "game/ov020_costs.h"
#include "game/ov020_events.h"
#include "game/ov020_queue.h"
#include "game/ov020_resolve.h"

/* Apply both losses before either gain. Losses start with the opponent, gains with the source. */
int Ov020_ResolveLifePointChanges(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int changes[2];
    int player;

    Ov020_ComputeEffectLifePointChanges(effect, changes);
    Ov020_BeginEventGroup();
    player = 1 - effect->player;
    if (changes[player] < 0) {
        Ov020_DealEffectDamage(effect, player, -changes[player]);
    }
    player = effect->player;
    if (changes[player] < 0) {
        Ov020_DealEffectDamage(effect, player, -changes[player]);
    }
    player = effect->player;
    if (changes[player] > 0) {
        Ov020_QueueGainLifePoints(player, changes[player]);
    }
    player = 1 - effect->player;
    if (changes[player] > 0) {
        Ov020_QueueGainLifePoints(player, changes[player]);
    }
    Ov020_EndEventGroup();
    return 0;
}
