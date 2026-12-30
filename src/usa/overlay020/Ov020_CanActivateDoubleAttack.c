#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateDoubleAttack(Ov020Effect *effect, Ov020Effect *unusedContext) {
    u32 i;

    if (data_ov020_0227fc6c.phase != 2) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                return 2;
            }
            i++;
        } while (i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 0;
}
