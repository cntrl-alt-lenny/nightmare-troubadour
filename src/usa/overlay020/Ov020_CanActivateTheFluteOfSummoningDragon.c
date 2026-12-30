#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetType(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a99c(int card);

int Ov020_CanActivateTheFluteOfSummoningDragon(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;
    int id;

    if (!Ov020_CanActivateSpecialSummonWithFreeZone(effect, context)) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x128b) > 0) {
        i = 0;
        if (i < gOv020_HandCounts[effect->player & 1].value) {
            do {
                id = gOv020_Duel.players[effect->player & 1].hand[i].id;
                if (Card_GetType(id) == 1 && !Card_IsSpecialSummonOnly(id) && func_0202a99c(id)) {
                    return 1;
                }
                i++;
            } while (i < gOv020_Duel.players[effect->player & 1].handCount);
        }
    }
    return 0;
}
