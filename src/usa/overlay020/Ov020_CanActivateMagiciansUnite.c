#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021c4b94(int player, int slot);

int Ov020_CanActivateMagiciansUnite(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int i;
    int count = 0;

    if (data_ov020_0227fc6c.phase != 2) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (Ov020_GetSlot(effect->player, i)->card.id != 0 && Ov020_GetSlot(effect->player, i)->faceUp != 0 &&
                Ov020_GetSlot(effect->player, i)->battlePosition == 0 && func_ov020_021c4b94(effect->player, i) == 0x12) {
            count++;
        }
    }
    return count >= 2;
}
