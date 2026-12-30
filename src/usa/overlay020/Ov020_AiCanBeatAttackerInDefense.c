#include "../game/ov020_core.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CountMonsters(int player);
extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_AiCanBeatAttackerInDefense(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020CardStats stats;
    int limit;
    int i;

    if (Ov020_CountMonsters(1 - effect->player) > 0) {
        limit = 0;
        for (i = 0; i < 5; i++) {
            if (Ov020_GetSlot(effect->player, i)->card.id != 0 &&
                Ov020_GetSlot(effect->player, i)->battlePosition == 0) {
                limit = limit > Ov020_GetSlotAttack(effect->player, i)
                            ? limit
                            : Ov020_GetSlotAttack(effect->player, i);
            }
        }
        for (i = 0; i < 5; i++) {
            if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0 &&
                Ov020_GetSlot(1 - effect->player, i)->battlePosition == 0) {
                Ov020_ComputeCardStats(1 - effect->player, i, &stats);
                if (stats.attack >= limit && stats.defense < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
