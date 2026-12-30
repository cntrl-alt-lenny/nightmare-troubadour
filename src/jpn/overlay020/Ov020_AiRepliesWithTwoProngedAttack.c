#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);

int Ov020_AiRepliesWithTwoProngedAttack(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int highest = 0;
    int i;

    for (i = 0; i < 5; i++) {
        if (highest <= Ov020_GetSlotAttack(effect->player, i)) {
            highest = Ov020_GetSlotAttack(effect->player, i);
        }
        if (highest <= Ov020_GetSlotDefense(effect->player, i)) {
            highest = Ov020_GetSlotDefense(effect->player, i);
        }
    }
    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->faceUp != 0) {
            if (Ov020_GetSlotAttack(1 - effect->player, i) > highest) {
                return 1;
            }
        }
    }
    return 0;
}
