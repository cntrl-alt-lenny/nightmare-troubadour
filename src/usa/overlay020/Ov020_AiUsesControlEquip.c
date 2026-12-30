#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_AiUsesControlEquip(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0 &&
                Ov020_GetSlot(1 - effect->player, i)->faceUp != 0) {
            if (Ov020_GetSlotAttack(1 - effect->player, i) >= 1800) {
                return 1;
            }
        }
    }
    return 0;
}
