#include "../game/ov020_player_fields.h"

int Ov020_CountCardsInArea(int player, int area) {
    switch (area) {
    case 12:
        return gOv020_ExtraCounts[player & 1].value;
    case 13:
        return gOv020_Duel_DeckCount[player & 1].value;
    case 14:
        return gOv020_Duel_GraveCount[player & 1].value;
    case 15:
        return gOv020_RemovedCounts[player & 1].value;
    case 11:
        return gOv020_HandCounts[player & 1].value;
    }
    return Ov020_GetSlot(player, area)->card.id != 0;
}
