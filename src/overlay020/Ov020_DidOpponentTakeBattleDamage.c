#include "game/ov020_battle.h"
#include "game/ov020_chain.h"

/* Whether the effect answers a damage event whose target is the other player. */
int Ov020_DidOpponentTakeBattleDamage(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == EVENT_DAMAGE) {
        return effect->damage.bits.target != effect->player;
    }
    return 0;
}
