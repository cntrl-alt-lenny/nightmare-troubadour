#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CountActiveCards(int id);

int Ov020_ResolveDarknessApproaches(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;
    int player;
    int slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        player = (u8)location;
        slot = (u8)((u16)location >> 8);
        if (Ov020_GetSlot(player, slot)->faceUp != 0) {
            Ov020_FlipCardByEffect(effect, player, slot, 0);
        }
    }
    return 0;
}
