#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_021c1c68(int player);
extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);
extern u32 Card_GetType(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a95c(int id);

int Ov020_CanActivateCallOfTheMummy(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;

    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (func_ov020_021c1c68(effect->player) != 0) {
        return 0;
    }
    if (Ov020_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            int id = gOv020_Duel.players[effect->player & 1].hand[i].id;

            if (Card_GetType(id) == 2 && Card_IsSpecialSummonOnly(id) == 0 && func_0202a95c(id) != 0) {
                return 1;
            }
            i++;
        } while (i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 0;
}
