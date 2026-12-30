#include "../game/ov020_player.h"
#include "../game/ov020_ai_targets.h"

extern int Card_GetFlipKind(int id);

/* An Ov020AiScore: 1 for a face-up monster with either flip kind, else 0. */
int Ov020_AiScoreFaceUpFlipMonster(int player, int slot) {
    int score = 0;

    if (Card_GetFlipKind(Ov020_GetSlot(player, slot)->card.id) != 0) {
        if (Ov020_GetSlot(player, slot)->faceUp != 0) {
            score = 1;
        }
    }
    return score;
}
