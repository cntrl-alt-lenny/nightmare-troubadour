#include "game/ov020_board.h"
#include "game/ov020_field.h"

/* Use one byte pointer for both the hands and the cards to keep the register order. */
int Ov020_AreBoardCardsAnimating(Ov020BoardEntries *board) {
    char *field = (char *)board;
    int player, area;
    char *entry = field + 0x3e0;
    char *extra;
    Ov020PileView *piles;

    for (player = 0; player < 2; player++, entry += (int)sizeof(Ov020HandView)) {
        if (Ov020_IsHandAnimating((Ov020HandView *)entry)) {
            return 1;
        }
    }
    extra = field + 0x1b8;
    piles = (Ov020PileView *)(field + 0x280);
    for (player = 0; player < 2; player++, extra += 0x64, field += 0xdc, piles += 4) {
        area = 0;
        entry = extra;
        for (; area < 5; area++, entry += (int)sizeof(Ov020BoardCard)) {
            if (Ov020_GetCardAnimationBusyValue((Ov020BoardCard *)entry)) {
                return 1;
            }
        }
        area = 0;
        entry = field;
        for (; area <= FIELD_SLOT; area++, entry += (int)sizeof(Ov020BoardCard)) {
            if (Ov020_GetCardAnimationBusyValue((Ov020BoardCard *)entry)) {
                return 1;
            }
        }
        for (area = EXTRA_DECK; area <= REMOVED; area++) {
            if (Ov020_IsPileAnimating(&piles[area - EXTRA_DECK])) {
                return 1;
            }
        }
    }
    return 0;
}
