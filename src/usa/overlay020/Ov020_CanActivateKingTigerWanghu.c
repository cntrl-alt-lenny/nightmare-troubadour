#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_CanActivateKingTigerWanghu(Ov020Effect *effect, Ov020Effect *unusedContext) {
    Ov020EventDetail *detail = &effect->detail;

    if (Ov020_GetSlot(detail->player, detail->slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(detail->player, detail->slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_GetSlotAttack(detail->player, detail->slot) <= 0x578;
}
