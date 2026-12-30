#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_GetSlotDefense(int player, int slot);

int Ov020_AiUsesMakiu(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    if (Ov020_CountFaceUpCardsOf(effect->player, 0xfbc) == 0) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0 &&
                Ov020_GetSlot(1 - effect->player, i)->faceUp != 0) {
            if (Ov020_GetSlotDefense(1 - effect->player, i) <= 2500) {
                return 1;
            }
        }
    }
    return 0;
}
