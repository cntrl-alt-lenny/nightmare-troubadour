#include "game/ov020_field.h"
#include "game/ov020_areas.h"
#include "game/ov020_chain.h"
#include "game/ov020_list_actions.h"

/* Every card in both Graveyards, the other player's first. */
void Ov020_ListCardsForSoulRelease(int player, int unused1, int unused2) {
    unsigned int i;
    int opponent = 1 - player;

    for (i = 0; i < DUEL.players[opponent & 1].graveCount; i++) {
        Ov020_AddToCardList(opponent, GRAVE, i);
    }
    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        Ov020_AddToCardList(player, GRAVE, i);
    }
}
