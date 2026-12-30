#include "../game/ov020_chain.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_choose_targets.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveAssaultOnGHQ(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        return Ov020_TryDestroyFirstTarget(effect) != 0 ? 0x7f : 0;
    case 0x7f:
        Ov020_SendDeckTopToGrave(1 - effect->player, 2, 1);
        return 0;
    }
    return 0;
}
