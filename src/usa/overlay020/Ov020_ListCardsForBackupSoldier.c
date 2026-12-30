#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_text.h"

extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsEffectMonster(int id);

/* Monsters without an effect and with at most 1500 ATK in the player's graveyard. */
void Ov020_ListCardsForBackupSoldier(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    i = 0;
    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        do {
            int id = DUEL.players[player & 1].grave[i].id;

            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 1500 &&
                    Card_IsEffectMonster(id) == 0) {
                Ov020_AddToCardList(player, GRAVE, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
