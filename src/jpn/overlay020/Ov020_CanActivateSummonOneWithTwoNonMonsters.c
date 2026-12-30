#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Card_IsMonster(int id);
extern int func_ov020_021c7b80(int player, int cardId);

int Ov020_CanActivateSummonOneWithTwoNonMonsters(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;
    int nonMonsters = 0;
    int summonable = 0;

    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            Ov020CardWord *card = &gOv020_Duel.players[effect->player & 1].hand[i];

            if (effect->copy != card->player + card->index * 2) {
                int id = card->id;

                if (Card_IsMonster(id) != 0) {
                    if (func_ov020_021c7b80(effect->player, (u16)id) != 0) {
                        summonable++;
                    }
                } else {
                    nonMonsters++;
                }
            }
            i++;
        } while (i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    if (summonable == 0) {
        return 0;
    }
    return nonMonsters >= 2;
}
