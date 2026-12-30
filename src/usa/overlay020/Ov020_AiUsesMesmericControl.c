#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_0224307c(int player, int target, int arg2, int arg3, int arg4);
extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_AiUsesMesmericControl(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;
    int bestAttack;

    if (Ov020_SlotHasEffect(1 - effect->player, 11, 0x12ce) == 0) {
        bestAttack = func_ov020_0224307c(effect->player, effect->player, -1, 1, 0);
        for (i = 0; i < 5; i++) {
            if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0 &&
                Ov020_GetSlot(1 - effect->player, i)->battlePosition == 0) {
                if (Ov020_GetSlotAttack(1 - effect->player, i) < bestAttack) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
