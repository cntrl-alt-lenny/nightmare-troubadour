#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_021c250c(int player, int cardId);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateLightenTheLoad(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;

    if (Ov020_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (data_ov020_0227fc6c.phase != 0 && func_ov020_021c250c(1 - effect->player, 0x178b) != 0) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 0;
}
