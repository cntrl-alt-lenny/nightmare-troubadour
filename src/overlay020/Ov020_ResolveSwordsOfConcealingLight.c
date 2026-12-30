#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern void func_ov020_021d595c(int player, int slot, u16 id, int opposing);

int Ov020_ResolveSwordsOfConcealingLight(Ov020Effect *effect) {
    int i;

    for (i = 0; i < 2; i++) {
        int player = data_ov020_0228204c.turnPlayer ^ i;
        int slot;

        for (slot = 0; slot <= 10; slot++) {
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                func_ov020_021d595c(player, slot, effect->id, player != effect->player);
            }
        }
    }
    return 0;
}
