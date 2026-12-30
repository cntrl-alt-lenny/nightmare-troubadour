#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_slot_effects.h"
#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_player.h"
#include "../game/ov020_effect_steps.h"

#define CHOSEN_CARDS 5

/* With filter 0, lists the player's Deck except copies marked as planted Parasite Paracide. Otherwise
 * player is the one who answers, and is shown the five cards named in requestValues[1..5], found by
 * card ID in the other player's Deck. */
void Ov020_ListCardsForPainfulChoice(int player, int unusedEffectId, int filter) {
    if (filter != 0) {
        int i;
        int other = 1 - player;
        Ov020Player *owner = &DUEL.players[other & 1];

        for (i = 0; i < CHOSEN_CARDS; i++) {
            u32 j;

            for (j = 0; j < owner->deckCount; j++) {
                if (DUEL.requestValues[1 + i] == owner->deck[j].id) {
                    break;
                }
            }
            Ov020_AddToCardList(other, DECK, j);
        }
        return;
    }
    {
        Ov020CardWord *card;
        Ov020Player *owner;
        u32 i = 0;

        if (gOv020_Duel_DeckCount[player & 1].value > i) {
            /* The offset is spelled out to keep the original's registers. */
            owner = (Ov020Player *)((char *)&DUEL + (int)sizeof(Ov020Player) * (player & 1));
            card = owner->deck;
            do {
                if (Ov020_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                            COPY_AT(card)) == 0) {
                    Ov020_AddToCardList(player, DECK, i);
                }
                i++;
                card++;
            } while (i < owner->deckCount);
        }
    }
}
