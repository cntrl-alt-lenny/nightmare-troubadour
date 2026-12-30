#include "game/ov020_areas.h"
#include "../game/ov020_board.h"

int Ov020_AreBoardCardsAnimating(Ov020BoardEntries *board) {
    int player, area;

    for (player = 0; player < 2; player++) {
        if (Ov020_IsHandAnimating(&board->hands[player])) {
            return 1;
        }
    }
    for (player = 0; player < 2; player++) {
        for (area = 0; area < 5; area++) {
            if (Ov020_GetCardAnimationBusyValue(&board->extra[player][area])) {
                return 1;
            }
        }
        for (area = 0; area <= FIELD_SLOT; area++) {
            if (Ov020_GetCardAnimationBusyValue(&board->field[player][area])) {
                return 1;
            }
        }
        for (area = EXTRA_DECK; area <= REMOVED; area++) {
            if (Ov020_IsPileAnimating(&board->piles[player][area - EXTRA_DECK])) {
                return 1;
            }
        }
    }
    return 0;
}
