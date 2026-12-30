#include "game/ov020_areas.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_saved_slots.h"

Ov020CardWord *Ov020_GetCardWord(int player, int area, int index) {
    int slot;

    switch (area) {
    case EXTRA_DECK:
        return &gOv020_Duel.players[player & 1].extra[index];
    case DECK:
        return &gOv020_Duel.players[player & 1].deck[index];
    case GRAVE:
        return &gOv020_Duel.players[player & 1].grave[index];
    case REMOVED:
        return &gOv020_Duel.players[player & 1].removed[index];
    case HAND:
        return &gOv020_Duel.players[player & 1].hand[index];
    }
    slot = area + index;
    if (slot > FIELD_SLOT) {
        if (player == gOv020_Battle.player && area == gOv020_Battle.slot) {
            return &gOv020_SavedBattleSlots[0].card;
        }
        return &gOv020_SavedTargetSlot.card;
    }
    return &Ov020_GetSlot(player, slot)->card;
}
