#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsToken(int id);

int Ov020_AiUsesCreatureSwap(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(effect->player, i)->faceUp != 0) {
            int id = Ov020_GetSlot(effect->player, i)->card.id;

            if (id == 0x118a || Card_IsToken(id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
