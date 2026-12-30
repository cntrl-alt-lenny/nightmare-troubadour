#include "game/card_ids.h"
#include "game/ov020_areas.h"
#include "game/ov020_ai.h"
#include "game/ov020_slot_effects.h"

int Ov020_AiUsesJadeInsectWhistle(Ov020Effect *effect) {
    return Ov020_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, PARASITE_PARACIDE);
}
