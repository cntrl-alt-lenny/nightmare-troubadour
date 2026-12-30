#include "../game/ov020_field.h"
#include "../game/ov020_ai_targets.h"

extern int Card_GetFlipKind(int id);

/* Slot score for the computer player's target choice: 1 for a face-down monster with
 * either flip kind, else 0. */
int Ov020_AiScoreFaceDownFlipMonster(int player, int slotIndex) {
    int score = 0;

    if (Card_GetFlipKind(Ov020_GetSlot(player, slotIndex)->card.id) != 0) {
        if (Ov020_GetSlot(player, slotIndex)->faceUp == 0) {
            score = 1;
        }
    }
    return score;
}
