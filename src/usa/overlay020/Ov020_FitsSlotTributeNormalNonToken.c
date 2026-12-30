#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetKind(int id);
extern int Ov020_CanTribute(int player, int a, int b);

int Ov020_FitsSlotTributeNormalNonToken(Ov020Effect *effect, int player, int slot) {
    if (Card_GetKind(Ov020_GetSlot(player, slot)->card.id) != 0) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || Ov020_GetSlot(player, slot)->faceUp != 0) {
            return 1;
        }
    }
    return 0;
}
