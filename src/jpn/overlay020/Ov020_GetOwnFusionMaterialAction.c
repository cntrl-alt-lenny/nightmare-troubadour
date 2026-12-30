#include "../game/ov020_chain.h"
#include "../game/ov020_fusion_rules.h"

/* Only the acting side of the current effect can use its cards as materials. */
int Ov020_GetOwnFusionMaterialAction(int player, int area, int index) {
    Ov020Effect *effect = EFFECTS.effect;

    if (player == (effect->player ^ effect->swapPlayer)) {
        return Ov020_GetHandOrFieldFusionAction(player, area, index);
    }
    return 0;
}
