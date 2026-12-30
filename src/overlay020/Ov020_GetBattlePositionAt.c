#include "game/ov020_areas.h"
#include "game/ov020_saved_slots.h"
#include "game/ov020_battle.h"

/* The battle position of the card at a place: 0 off the field. For a field place (area + index)
 * past the Field Spell it is that of one of the two saved battle slots. */
int Ov020_GetBattlePositionAt(int player, int area, int index) {
    int slot;
    Ov020Slot *saved;

    switch (area) {
    case HAND:
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        return 0;
    }
    slot = area + index;
    if (slot > FIELD_SLOT) {
        if (player == BATTLE.player && area == BATTLE.slot) {
            saved = gOv020_SavedBattleSlots;
        } else {
            saved = &gOv020_SavedTargetSlot;
        }
        return saved->battlePosition;
    }
    return Ov020_GetSlot(player, slot)->battlePosition;
}
