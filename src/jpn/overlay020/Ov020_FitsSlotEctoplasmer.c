#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanTribute(int player, int a, int b);

int Ov020_FitsSlotEctoplasmer(Ov020Effect *effect, int player, int slot) {
    if (Ov020_CanTribute(data_ov020_0227f9cc.turnPlayer, player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
