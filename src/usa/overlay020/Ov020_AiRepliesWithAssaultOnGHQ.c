#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "../game/ov020_ai.h"

extern int Card_GetFlipKind(int id);

/* The player has a face-up monster with either flip kind. */
int Ov020_AiRepliesWithAssaultOnGHQ(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int slot;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        int id = Ov020_GetSlot(effect->player, slot)->card.id;

        if (Ov020_GetSlot(effect->player, slot)->faceUp != 0) {
            if (Card_GetFlipKind(id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
