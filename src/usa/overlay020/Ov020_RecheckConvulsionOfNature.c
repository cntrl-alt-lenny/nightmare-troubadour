#include "../game/ov020_duel.h"
#include "game/card_ids.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_recheck.h"

int Ov020_RecheckConvulsionOfNature(void) {
    int reverseDecks = Ov020_CountActiveCards(CONVULSION_OF_NATURE) > 0;

    if (reverseDecks == ((gOv020_Duel.flags >> 2) & 1)) {
        return 0;
    }
    Ov020_QueueReverseDecks(reverseDecks);
    return 1;
}
