#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "game/ov020_areas.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_field.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_effect_steps.h"

void Ov020_ListCardsForDeckExceptMarkedParasite(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    Ov020CardWord *p;

    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        p = DUEL.players[player & 1].deck;
        do {
            if (Ov020_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE, p->index * 2 +
                    p->player) == 0) {
                Ov020_AddToCardList(player, DECK, i);
            }
            i++;
            p++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
