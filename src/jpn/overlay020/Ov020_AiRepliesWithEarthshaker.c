#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetAttribute(int id);

int Ov020_AiRepliesWithEarthshaker(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int slot;
    int previous = 0;
    int id;

    for (slot = 0; slot <= 4; slot++) {
        id = Ov020_GetSlot(1 - effect->player, slot)->card.id;
        if (id != 0 && Ov020_GetSlot(1 - effect->player, slot)->faceUp != 0 &&
                previous != Card_GetAttribute(id) && (int)Card_GetAttribute(id) < 7) {
            if (previous != 0) {
                return 1;
            }
            previous = Card_GetAttribute(id);
        }
    }
    return 0;
}
