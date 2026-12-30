#include "../game/ov020_chain.h"
#include "../game/ov020_resolve_moves.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ResolveCursedSealOfTheForbiddenSpell(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 5, previous->id);
        return 0x7f;
    case 0x7f:
        Ov020_ResolveNegateAndDestroyEffect(effect, previous);
        break;
    }
    return 0;
}
