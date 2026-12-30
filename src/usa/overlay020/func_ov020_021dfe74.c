#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetType(int id);
extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_021dfe74(Ov020Effect *effect, int player, int slot) {
    u32 id = Ov020_GetSlot(player, slot)->card.id;

    if (slot >= 5) {
        return 0;
    }
    if (Card_GetType(id) != 10) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || Ov020_GetSlot(player, slot)->faceUp != 0) {
            return 1;
        }
    }
    return 0;
}
