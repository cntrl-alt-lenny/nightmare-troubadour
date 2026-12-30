#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_list_actions.h"

/* Every card in both Graveyards, the other player's first. */
void Ov020_ListCardsForSoulRelease(int player, int unused1, int unused2) {
    unsigned int i;
    int opponent = 1 - player;

    i = 0;
    if (i < gOv020_Duel_GraveCount[opponent & 1].value) {
        do {
            Ov020_AddToCardList(opponent, GRAVE, i);
            i++;
        } while (i < gOv020_Duel.players[opponent & 1].graveCount);
    }
    i = 0;
    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        do {
            Ov020_AddToCardList(player, GRAVE, i);
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
