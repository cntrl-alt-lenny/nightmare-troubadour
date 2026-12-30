#include "../game/ov020_chain.h"
#include "../game/ov020_slot_effects.h"

int Ov020_HasPlayerStartedEffect(int id) {
    Ov020Effect effect = {0};
    effect.id = id;
    effect.category = 3;
    return Ov020_FindEffectRecord(&effect) != 0;
}
