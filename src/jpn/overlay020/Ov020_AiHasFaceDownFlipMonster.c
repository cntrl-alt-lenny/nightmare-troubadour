#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "../game/ov020_ai.h"

extern int Card_GetFlipKind(int id);

/* A face-down monster with a Flip kind on the effect's own side. */
int Ov020_AiHasFaceDownFlipMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int slot;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (Card_GetFlipKind(Ov020_GetSlot(effect->player, slot)->card.id) != 0) {
            if (Ov020_GetSlot(effect->player, slot)->faceUp == 0) {
                return 1;
            }
        }
    }
    return 0;
}
