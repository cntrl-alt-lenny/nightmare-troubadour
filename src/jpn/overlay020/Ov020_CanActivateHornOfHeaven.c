#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);

int Ov020_CanActivateHornOfHeaven(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int player = effect->eventPlayer;
    int slot = effect->eventSlot;

    if (effect->event != 0x1f && effect->event != 0x20 && effect->event != 0x21) {
        return 0;
    }
    if (slot > 10) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    return Ov020_CountTributableMonstersExcept(effect->player,
                                               (u16)((u8)player | ((u8)slot << 8))) != 0;
}
