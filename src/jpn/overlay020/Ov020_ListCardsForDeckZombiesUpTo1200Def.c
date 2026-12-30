#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/card_text.h"
#include "../game/ov020_list_actions.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetDefenceOrUnknown(int id);

void Ov020_ListCardsForDeckZombiesUpTo1200Def(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov020CardWord *slot;
    if (gOv020_Duel_DeckCount[player & 1].value <= i) return;
    slot = gOv020_Duel.players[player & 1].deck;
    do {
        int id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_GetDefenceOrUnknown(id) <= 0x4b0 && Card_GetType(id) == 2)
            Ov020_AddToCardList(player, DECK, i);
        i++;
        slot++;
    } while (i < gOv020_Duel.players[player & 1].deckCount);
}
