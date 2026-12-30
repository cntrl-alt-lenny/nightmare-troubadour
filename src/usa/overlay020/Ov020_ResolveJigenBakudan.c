#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov020_ResolveJigenBakudan(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;
    int sum;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->event == 2) {
        sum = 0;
        for (i = 0; i < 5; i++) {
            if (Ov020_GetSlot(effect->player, i)->card.id != 0) {
                sum += Ov020_GetSlotAttack(effect->player, i);
            }
        }
        Ov020_DestroySlots(effect, 0x1f << (effect->player * 16));
        Ov020_DealEffectDamage(effect, 1 - effect->player, (sum + 1) >> 1);
    } else {
        Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 1);
    }
    return 0;
}
