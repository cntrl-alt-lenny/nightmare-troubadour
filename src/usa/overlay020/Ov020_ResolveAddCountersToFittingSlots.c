#include "../game/ov020_turn_view.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_queue.h"

int Ov020_ResolveAddCountersToFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int k;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        k = data_ov020_0227fc6c.turnPlayer ^ i;
        for (j = 0; j <= 10; j++) {
            if (Ov020_EffectStillFitsSlot(effect, k, j) != 0) {
                Ov020_QueueChangeCappedCounters(k, j, 1);
            }
        }
    }
    return 0;
}
