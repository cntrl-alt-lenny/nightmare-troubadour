#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_summon_rules.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);

void Ov020_ListCardsForAgido(int player, int unused, int kind) {
    int i = 0;
    int b0 = player & 1;
    int id;
    Ov020CardWord *row;
    if (gOv020_Duel_GraveCount[b0].value <= i) return;
    row = gOv020_Duel.players[b0].grave;
    do {
        id = row->id;
        if (Card_GetType(id) == 17 && Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
            if (kind == ((int)Card_GetLevel(id) >= 6 ? 6 : (int)Card_GetLevel(id))) {
                Ov020_AddToCardList(player, GRAVE, i);
            }
        }
        i++;
        row++;
    } while (i < gOv020_Duel.players[b0].graveCount);
}
