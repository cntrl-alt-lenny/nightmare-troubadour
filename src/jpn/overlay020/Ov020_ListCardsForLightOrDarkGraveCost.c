#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_text.h"

void Ov020_ListCardsForLightOrDarkGraveCost(int player, int unusedEffectId, int filter) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = gOv020_Duel_GraveCount[side].value;

    if (count > idx) {
        int id;
        Ov020CardWord *row = DUEL.players[side].grave;
        Ov020Player *base = &DUEL.players[side];
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Ov020_CardHasAttribute(id, filter ? 2 : 1) != 0) {
                    Ov020_AddToCardList(player, GRAVE, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
