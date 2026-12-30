#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_saved_slots.h"
#include "game/ov020_battle.h"
#include "game/ov020_slot_stats.h"

/* The card id in a pile or slot. Past the last slot, a saved battle card is meant. */
int Ov020_GetRawCardIdAt(int player, int area, int index) {
    int slot;
    Ov020CardWord *card;
    switch (area) {
    case EXTRA_DECK:
        return DUEL.players[player & 1].extra[index].id;
    case DECK:
        return DUEL.players[player & 1].deck[index].id;
    case GRAVE:
        return DUEL.players[player & 1].grave[index].id;
    case REMOVED:
        return DUEL.players[player & 1].removed[index].id;
    case HAND:
        return DUEL.players[player & 1].hand[index].id;
    }
    slot = area + index;
    if (slot > FIELD_SLOT) {
        if (player == BATTLE.player && area == BATTLE.slot)
            card = &gOv020_SavedBattleSlots[0].card;
        else
            card = &gOv020_SavedTargetSlot.card;
        return card->id;
    }
    return Ov020_GetSlot(player, slot)->card.id;
}
