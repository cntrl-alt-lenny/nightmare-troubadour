#include "../game/ov020_battle.h"

extern int Ov020_CountFaceUpCardsOfExcept(int player, int card, int slot);

int Ov020_CanActivateRedirectAttackOnOwnMonster(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous && previous->id == effect->id) {
        return 0;
    }
    if (effect->event == 0x12 || effect->event == 0x13) {
        int player = gOv020_Battle.other;
        int slot = gOv020_Battle.otherSlot;

        if (gOv020_Battle.player == 1 - effect->player && player == effect->player && slot <= 4 &&
                Ov020_GetSlot(player, slot)->card.id != 0 &&
                Ov020_CountFaceUpCardsOfExcept(player, 0x13c7, slot) > 0) {
            return 1;
        }
    }
    return 0;
}
