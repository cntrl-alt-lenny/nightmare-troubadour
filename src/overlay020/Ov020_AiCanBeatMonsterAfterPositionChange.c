#include "game/ov020_effect.h"
#include "game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);

int Ov020_AiCanBeatMonsterAfterPositionChange(Ov020Effect *effect) {
    int stats[6];
    int limit = 0;
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(effect->player, i)->card.id != 0 &&
            Ov020_GetSlot(effect->player, i)->battlePosition == 0) {
            if (limit <= Ov020_GetSlotAttack(effect->player, i)) {
                limit = Ov020_GetSlotAttack(effect->player, i);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        if (Ov020_EffectFitsSlot(effect, 1 - effect->player, i) != 0) {
            Ov020_ComputeCardStats(1 - effect->player, i, stats);
            if (Ov020_GetSlot(1 - effect->player, i)->battlePosition == 0) {
                if (stats[4] >= limit && stats[5] < limit) {
                    return 1;
                }
            } else {
                if (stats[5] >= limit && stats[4] < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
