#include "game/ov020_areas.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_list_actions.h"

/* Ov020_ListCardsForLightenTheLoad: adds this hand card to the card list if it has level 7 or higher. */
#include "../game/ov020_duel.h"

void Ov020_ListCardsForLightenTheLoad(int player, int unused, int index) {
    Ov020CardWord *card = &gOv020_Duel.players[player & 1].hand[index];

    if (func_ov020_021c3e78(player, card->index * 2 + card->player) < 7) return;
    Ov020_AddToCardList(player, HAND, index);
}
