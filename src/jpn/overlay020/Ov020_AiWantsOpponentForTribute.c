#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int func_ov020_021c126c(int player, int cardId, int exceptPosition);
extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3e78(int player, int copy);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);

int Ov020_AiWantsOpponentForTribute(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 i;

    if (func_ov020_021c126c(1 - effect->player, 0, -1) > 0 &&
            !((Ov020_GetSlot(effect->player, 11)->flags >> 17) & 1)) {
        i = 0;
        if (i < gOv020_HandCounts[effect->player & 1].value) {
            do {
                int id = gOv020_Duel.players[effect->player & 1].hand[i].id;

                if (Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 &&
                        Ov020_CountFreeMonsterZones(effect->player) != 0) {
                    Ov020CardWord *entry = &gOv020_Duel.players[effect->player & 1].hand[i];
                    int level = func_ov020_021c3e78(effect->player, entry->player + entry->index * 2);

                    if (level >= 7) {
                        if (Ov020_AiFindPreferredTribute(effect->player, 1) >= 0) {
                            return 1;
                        }
                    } else if (level >= 5) {
                        return 1;
                    }
                }
                i++;
            } while (i < gOv020_Duel.players[effect->player & 1].handCount);
        }
    }
    return 0;
}
