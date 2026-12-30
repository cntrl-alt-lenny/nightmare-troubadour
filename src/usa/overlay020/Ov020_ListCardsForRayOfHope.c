#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/card_text.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_slot_stats.h"

void Ov020_ListCardsForRayOfHope(int player, int unused1, int unused2) {
    unsigned int i = 0;
    Ov020CardWord *p;
    int side = player & 1;
    if (gOv020_Duel_GraveCount[side].value > i) {
        p = gOv020_Duel.players[side].grave;
        do {
            int id = p->id;
            if (Card_IsMonster(id) != 0 && Ov020_CardHasAttribute(id, 1) != 0)
                Ov020_AddToCardList(player, GRAVE, i);
            i++;
            p++;
        } while (i < gOv020_Duel.players[side].graveCount);
    }
}
