#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/card_text.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_slot_stats.h"

extern int Card_GetAttackOrUnknown(int id);
void Ov020_ListCardsForSalvage(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = gOv020_Duel_GraveCount[side].value;
    if (count > idx) {
        int id;
        Ov020CardWord *row = gOv020_Duel.players[side].grave;
        Ov020Player *base = &gOv020_Duel.players[side];
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 0x5dc && Ov020_CardHasAttribute(id, 3) != 0) {
                Ov020_AddToCardList(player, GRAVE, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
