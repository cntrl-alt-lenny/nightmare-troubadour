#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"

extern unsigned int Card_GetType(int id);

/* The Spell cards in the player's Grave. */
void Ov020_ListCardsForGraveSpellRecovery(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    unsigned int index = 0;
    unsigned int count = gOv020_Duel_GraveCount[side].value;

    if (count > index) {
        Ov020CardWord *card = DUEL.players[side].grave;
        Ov020Player *state = &DUEL.players[side];
        do {
            int id = card->id;
            if (Card_GetType(id) == CARD_TYPE_SPELL) {
                Ov020_AddToCardList(player, GRAVE, index);
            }
            index++;
            card++;
        } while (index < state->graveCount);
    }
}
