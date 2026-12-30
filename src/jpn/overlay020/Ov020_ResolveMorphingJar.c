#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_events.h"
#include "../game/ov020_piles.h"

/* Empties both hands, one card at each call, then each player draws five cards. */
int Ov020_ResolveMorphingJar(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        player = effect->player;
        if (gOv020_HandCounts[player & 1].value == 0) {
            return 0x7f;
        }
        Ov020_DiscardHandCard(player, 0, 0);
        return RESOLVE_BEGIN;
    case 0x7f:
        player = 1 - effect->player;
        if (gOv020_HandCounts[player & 1].value == 0) {
            return 0x7e;
        }
        Ov020_DiscardHandCard(player, 0, 1);
        return 0x7f;
    case 0x7e:
        Ov020_BeginEventGroup();
        Ov020_QueueEffectDraw(effect->player, 5);
        return 0x7d;
    case 0x7d:
        Ov020_QueueEffectDraw(1 - effect->player, 5);
        Ov020_EndEventGroup();
        return 0x7c;
    }
    return 0;
}
