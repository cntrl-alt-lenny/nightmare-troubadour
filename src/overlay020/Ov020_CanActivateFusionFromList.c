#include "game/ov020_duel_info.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateFusionFromList(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;

    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (player == gOv020_DuelInfo.localPlayer) {
        data_ov020_0228204c.unkA3C = 14;
    }
    if (Ov020_CountListableCards(player, effect->id, 0) == 0) {
        return 0;
    }
    return 1;
}
