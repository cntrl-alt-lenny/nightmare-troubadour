#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021bc85c(int player, int slot);
extern int Card_IsToken(int id);
extern int Card_HasSameName(int first, int second);

int Ov020_FitsSlotDeltaAttacker(Ov020Effect *effect, int player, int slot) {
    int i;
    int count;
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_ov020_021bc85c(player, slot) == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i <= 4; i++) {
        if (Ov020_GetSlot(player, i)->faceUp != 0) {
            if (Card_HasSameName(Ov020_GetSlot(player, i)->card.id, id) != 0) {
                count++;
            }
        }
    }
    return count == 3;
}
