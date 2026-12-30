#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0223aa8c(int player, int copy);

int Ov020_CanActivateUltimateOffering(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int allowedPhase;
    u32 i;

    if (data_ov020_0227fc6c.turnPlayer == effect->player) {
        allowedPhase = data_ov020_0227fc6c.phase == 2 || data_ov020_0227fc6c.phase == 4;
    } else {
        allowedPhase = data_ov020_0227fc6c.phase == 3;
    }
    if (allowedPhase) {
        i = 0;
        if (i < gOv020_HandCounts[effect->player & 1].value) {
            do {
                if (func_ov020_0223aa8c(effect->player,
                        gOv020_Duel.players[effect->player & 1].hand[i].player +
                        gOv020_Duel.players[effect->player & 1].hand[i].index * 2)) {
                    return 2;
                }
                i++;
            } while (i < gOv020_Duel.players[effect->player & 1].handCount);
        }
    }
    return effect->category != 3;
}
