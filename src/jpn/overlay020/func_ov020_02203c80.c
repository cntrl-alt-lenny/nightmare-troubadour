#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern void func_ov020_021d3c04(int player, int slot, int faceUp);
extern void func_ov020_021db884(int player, u16 card);
extern void Ov020_QueueWait(int threshold);

int func_ov020_02203c80(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        u16 card = Ov020_GetSlot(player, slot)->card.id;

        if (card != 0 && player != effect->player
                && Ov020_GetSlot(player, slot)->faceUp == 0) {
            func_ov020_021d3c04(player, slot, 1);
            func_ov020_021db884(player, card);
            Ov020_QueueWait(0x1e);
            func_ov020_021d3c04(player, slot, 0);
        }
    }
    return 0;
}
