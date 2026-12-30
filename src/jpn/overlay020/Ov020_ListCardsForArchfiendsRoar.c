#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/card_text.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_summon_rules.h"

extern int Card_IsArchfiend(int id);

void Ov020_ListCardsForArchfiendsRoar(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov020CardWord *slot;
    if (gOv020_Duel_GraveCount[player & 1].value <= i) return;
    slot = gOv020_Duel.players[player & 1].grave;
    do {
        int id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_IsArchfiend(id) != 0 && Ov020_CanSpecialSummonFromGrave(player, player, i) != 0)
            Ov020_AddToCardList(player, GRAVE, i);
        i++;
        slot++;
    } while (i < gOv020_Duel.players[player & 1].graveCount);
}
