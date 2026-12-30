#include "../game/ov020_core.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_021c018c(int player, int slot, int mode);

int Ov020_AiUsesCard4919(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020CardStats stats;
    int i;
    int stat;

    if (Ov020_CanStillEnterBattlePhase(effect->player) != 0 &&
        func_ov020_021c018c(effect->player, effect->slot, 1) != 0) {
        for (i = 0; i <= 4; i++) {
            if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0) {
                Ov020_ComputeCardStats(1 - effect->player, i, &stats);
                stat = Ov020_GetSlot(1 - effect->player, i)->battlePosition != 0 ? stats.defense : stats.attack;
                if (stat >= 1000 && stat < 2000) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
