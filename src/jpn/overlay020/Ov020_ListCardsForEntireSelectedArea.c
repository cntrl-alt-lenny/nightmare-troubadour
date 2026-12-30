#include "../game/ov020_list_actions.h"
#include "game/ov020_areas.h"
#include "../game/ov020_player_fields.h"

/* Lists every card of one of the player's piles; filter is the area. The second parameter is not
 * used. */
void Ov020_ListCardsForEntireSelectedArea(int player, int unused, int filter) {
    int i;
    int count;

    switch (filter) {
    case GRAVE:
        count = gOv020_Duel_GraveCount[player & 1].value;
        break;
    case EXTRA_DECK:
        count = gOv020_ExtraCounts[player & 1].value;
        break;
    case REMOVED:
        count = gOv020_RemovedCounts[player & 1].value;
        break;
    case DECK:
        count = gOv020_Duel_DeckCount[player & 1].value;
        break;
    }

    for (i = 0; i < count; i++) {
        Ov020_AddToCardList(player, filter, i);
    }
}
