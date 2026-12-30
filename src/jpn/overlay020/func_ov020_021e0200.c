#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsGravekeeper(int id);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int func_ov020_021e0200(Ov020Effect *effect, int player, int slot) {
    int cardId = Ov020_GetSlot(player, slot)->card.id;

    if (slot > 4) {
        return 0;
    }
    if (Card_IsGravekeeper(cardId) == 0) {
        return 0;
    }
    if (cardId == 0x158c) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || Ov020_GetSlot(player, slot)->faceUp != 0) {
            return 1;
        }
    }
    return 0;
}
