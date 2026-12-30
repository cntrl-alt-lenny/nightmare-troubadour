#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_ai.h"

int Ov020_AiChooseRandomFittingTarget(Ov020Effect *effect, int player) {
    int slots[FIELD_SLOT + 1];
    int i;
    int k, slot, attempt;

    for (i = 0; i <= FIELD_SLOT; i++) {
        slots[i] = i;
    }
    for (i = FIELD_SLOT; i > 0; i--) {
        int j = Ov020_Random(i + 1);
        int swap = slots[i];
        slots[i] = slots[j];
        slots[j] = swap;
    }
    for (attempt = 0; attempt < 2; attempt++) {
        for (k = 0; k <= FIELD_SLOT; k++) {
            slot = slots[k];
            if (Ov020_EffectFitsSlot(effect, player, slot)) {
                Ov020_AddTarget(effect, player, slot);
                return 1;
            }
        }
        player ^= 1;
    }
    return 0;
}
