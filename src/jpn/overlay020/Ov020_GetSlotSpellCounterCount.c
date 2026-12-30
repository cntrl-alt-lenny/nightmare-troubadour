#include "../game/ov020_player_fields.h"
#include "../game/ov020_counters.h"

extern int Card_GetSpellCounterLimit(int card);

/* The slot's counter if Card_GetSpellCounterLimit allows the card any, else 0. */
int Ov020_GetSlotSpellCounterCount(int player, int slot) {
    if (Card_GetSpellCounterLimit(Ov020_GetSlot(player, slot)->card.id) == 0) {
        return 0;
    }
    return (int)Ov020_GetSlot(player, slot)->counter;
}
