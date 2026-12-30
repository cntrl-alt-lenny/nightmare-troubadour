#include "../game/ov020_core.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_AiCanBeatMonsterAfterPositionChange(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020CardStats stats;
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
            Ov020_ComputeCardStats(1 - effect->player, i, &stats);
            if (Ov020_GetSlot(1 - effect->player, i)->battlePosition == 0) {
                if (stats.attack >= limit && stats.defense < limit) {
                    return 1;
                }
            } else {
                if (stats.defense >= limit && stats.attack < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
