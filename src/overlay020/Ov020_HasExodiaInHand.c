#include "game/ov020_turn.h"
#include "game/card_ids.h"
#include "game/ov020_card_search.h"

int Ov020_HasExodiaInHand(int player) {
    if (Ov020_CountInHand(player, RIGHT_LEG_OF_THE_FORBIDDEN_ONE) == 0) {
        return 0;
    }
    if (Ov020_CountInHand(player, LEFT_LEG_OF_THE_FORBIDDEN_ONE) == 0) {
        return 0;
    }
    if (Ov020_CountInHand(player, RIGHT_ARM_OF_THE_FORBIDDEN_ONE) == 0) {
        return 0;
    }
    if (Ov020_CountInHand(player, LEFT_ARM_OF_THE_FORBIDDEN_ONE) == 0) {
        return 0;
    }
    return Ov020_CountInHand(player, EXODIA_THE_FORBIDDEN_ONE) != 0;
}
