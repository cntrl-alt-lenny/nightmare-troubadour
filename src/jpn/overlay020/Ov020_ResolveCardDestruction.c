#include "../game/ov020_turn_view.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_events.h"
#include "../game/ov020_piles.h"

/* targets[player] keeps how many cards each player discards, and so draws. */
int Ov020_ResolveCardDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i, j, player;
    int step;

    if (effect->effectNegated) {
        return 0;
    }
    switch (step = EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0227f9cc.turnPlayer ^ i;
            effect->targets[player] = DUEL.players[player & 1].handCount;
            for (j = DUEL.players[player & 1].handCount - 1; j >= 0; j--) {
                Ov020_DiscardHandCard(player, j, effect->player != player ? 1 : 0);
            }
        }
        return 0x7f;
    case 0x7f:
        Ov020_BeginEventGroup();
        Ov020_QueueEffectDraw(data_ov020_0227f9cc.turnPlayer, effect->targets[data_ov020_0227f9cc.turnPlayer]);
        return 0x7e;
    case 0x7e:
        player = 1 - data_ov020_0227f9cc.turnPlayer;
        Ov020_QueueEffectDraw(player, effect->targets[player]);
        Ov020_EndEventGroup();
        return 0x7d;
    }
    return 0;
}
