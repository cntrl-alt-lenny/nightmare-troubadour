#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern void func_ov020_021d3dcc(int player, int slot, int faceUp);
extern void func_ov020_021dba4c(int player, u16 card);
extern void Ov020_QueueWait(int threshold);

int func_ov020_02203f1c(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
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
            func_ov020_021d3dcc(player, slot, 1);
            func_ov020_021dba4c(player, card);
            Ov020_QueueWait(0x1e);
            func_ov020_021d3dcc(player, slot, 0);
        }
    }
    return 0;
}
