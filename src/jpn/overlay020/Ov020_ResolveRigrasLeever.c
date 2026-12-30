#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_events.h"
#include "../game/ov020_request.h"

/* Each player with cards in hand discards one, this card's player first. */
int Ov020_ResolveRigrasLeever(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        int player = effect->player;
        if (gOv020_HandCounts[player & 1].value != 0) {
            Ov020_RequestDiscard(player, 1, 0, 0);
        }
        return 0x7e;
    }
    case 0x7e: {
        int player = 1 - effect->player;
        if (gOv020_HandCounts[player & 1].value != 0) {
            Ov020_RequestDiscard(player, 1, 0, 1);
        }
        return 0x7d;
    }
    case 0x7d:
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
