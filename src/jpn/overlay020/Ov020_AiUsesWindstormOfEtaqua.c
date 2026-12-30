#include "../game/ov020_core.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);

int Ov020_AiUsesWindstormOfEtaqua(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020CardStats stats;
    int attack;
    int defence;
    int i;

    Ov020_AiGetHighestAttackAndDefense(effect->player, &attack, &defence, 1);
    for (i = 0; i <= 4; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0 &&
            Ov020_GetSlot(1 - effect->player, i)->faceUp != 0) {
            Ov020_ComputeCardStats(1 - effect->player, i, &stats);
            if (Ov020_GetSlot(1 - effect->player, i)->battlePosition != 0) {
                if (stats.defense > attack && stats.attack < attack) {
                    return 1;
                }
            } else {
                if (stats.attack > attack && stats.defense < attack) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
