#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);

int Ov020_AiShouldRevealSetMonsters(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i, j;
    int count = 0;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov020_GetSlot(i, j)->card.id != 0) {
                if (Card_IsEffectMonster(Ov020_GetSlot(i, j)->card.id) != 0) {
                    count++;
                }
            }
        }
    }
    if (gOv020_Duel.players[(1 - effect->player) & 1].lifePoints <= count * 500) {
        return 1;
    }
    count = 0;
    for (j = 0; j < 5; j++) {
        if (Ov020_GetSlot(1 - effect->player, j)->card.id != 0 &&
            Ov020_GetSlot(1 - effect->player, j)->faceUp == 0) {
            count++;
        }
        if (Ov020_GetSlot(effect->player, j)->card.id != 0 &&
            Ov020_GetSlot(effect->player, j)->faceUp == 0) {
            if (Card_GetFlipKind(Ov020_GetSlot(effect->player, j)->card.id) != 0) {
                return 0;
            }
        }
    }
    return count > 0;
}
