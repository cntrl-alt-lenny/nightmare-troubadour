#include "../game/ov020_card_word.h"
#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "game/card_ids.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_slot_effects.h"

/* Check the copy removed from the hand for the life point penalty. */
void Ov020_QueueRemoveHandCardAndCheckPenalty(int player, int handIndex) {
    if (handIndex < 0) {
        return;
    }

    Ov020CardWord *card = Ov020_GetCardWord(player, HAND, handIndex);
    Ov020_QueueRemoveFromPlayByHandCopy(player, card, 0);

    int copy = COPY_AT(card);

    if (Ov020_SlotHasEffectValue(player, PLAYER_EFFECTS, GRAVEROBBER, copy) == 0) {
        return;
    }

    Ov020_QueueShowCardEffect(player, GRAVEROBBER);
    Ov020_QueueLoseLifePointsByEffect(player, 2000, 0, GRAVEROBBER);
}
