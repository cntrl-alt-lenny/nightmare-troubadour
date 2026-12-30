#include "game/ov020_effect.h"
#include "game/ov020_player.h"

extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);

int Ov020_AiUsesWindstormOfEtaqua(Ov020Effect *effect) {
    int stats[6];
    int attack;
    int defence;
    int i;

    Ov020_AiGetHighestAttackAndDefense(effect->player, &attack, &defence, 1);
    for (i = 0; i <= 4; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0 &&
            Ov020_GetSlot(1 - effect->player, i)->faceUp != 0) {
            Ov020_ComputeCardStats(1 - effect->player, i, stats);
            if (Ov020_GetSlot(1 - effect->player, i)->battlePosition != 0) {
                if (stats[5] > attack && stats[4] < attack) {
                    return 1;
                }
            } else {
                if (stats[4] > attack && stats[5] < attack) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
