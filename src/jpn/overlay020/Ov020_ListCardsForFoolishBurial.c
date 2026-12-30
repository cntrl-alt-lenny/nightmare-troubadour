#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "game/ov020_areas.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_text.h"

/* The Deck monsters, without the copies recorded under Parasite Paracide's effect key. */
void Ov020_ListCardsForFoolishBurial(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    unsigned int index = 0;
    if (gOv020_Duel_DeckCount[side].value > index) {
        Ov020CardWord *card = DUEL.players[side].deck;
        Ov020Player *state = &DUEL.players[side];
        do {
            if (Card_IsMonster(card->id) != 0) {
                if (Ov020_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                        COPY_AT(card)) == 0) {
                    Ov020_AddToCardList(player, DECK, index);
                }
            }
            index++;
            card++;
        } while (index < state->deckCount);
    }
}
