#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

typedef int (*Filter)(int player, int slot, int index);

extern int func_ov020_021c13b0(int player, int cardId, int exceptPosition);
extern int func_ov020_0224dbec(int player, Filter filter);
extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3fbc(int player, int copy);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);
extern int func_ov020_02251ec4(void);

int Ov020_AiUsesCostDown(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int excluded;
    int i;
    int id;

    if (func_ov020_021c13b0(1 - effect->player, 0, -1) > 0 &&
            !((Ov020_GetSlot(effect->player, 11)->flags >> 17) & 1)) {
        /* the filter ignores the arguments it is called with */
        excluded = func_ov020_0224dbec(effect->player, (Filter)func_ov020_02251ec4);
        i = 0;
        if (i < gOv020_HandCounts[effect->player & 1].value) {
            do {
                id = gOv020_Duel.players[effect->player & 1].hand[i].id;
                if (i != excluded && Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 &&
                        Ov020_CountFreeMonsterZones(effect->player) != 0) {
                    Ov020CardWord *card = &gOv020_Duel.players[effect->player & 1].hand[i];
                    int level = func_ov020_021c3fbc(effect->player,
                            card->player + card->index * 2);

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
