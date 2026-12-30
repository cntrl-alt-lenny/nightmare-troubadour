#include "game/ov020_effect.h"
#include "game/ov020_player.h"

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);

int Ov020_AiUsesCard4919(Ov020Effect *effect) {
    int stats[6];
    int i;
    int stat;

    if (Ov020_CanStillEnterBattlePhase(effect->player) != 0 &&
        func_ov020_021c2248(effect->player, effect->slot, 1) != 0) {
        for (i = 0; i <= 4; i++) {
            if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0) {
                Ov020_ComputeCardStats(1 - effect->player, i, stats);
                stat = Ov020_GetSlot(1 - effect->player, i)->battlePosition != 0 ? stats[5] : stats[4];
                if (stat >= 1000 && stat < 2000) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
