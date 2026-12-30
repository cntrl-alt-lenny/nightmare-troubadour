#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021d36d8(int player, int slot, u16 id, int opposing);

int Ov020_ResolveSwordsOfConcealingLight(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = 0; i < 2; i++) {
        int player = data_ov020_0227f9cc.turnPlayer ^ i;
        int slot;

        for (slot = 0; slot <= 10; slot++) {
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                func_ov020_021d36d8(player, slot, effect->id, player != effect->player);
            }
        }
    }
    return 0;
}
