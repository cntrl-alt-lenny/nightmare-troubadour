#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveDestroyAndDamageBoth(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;
    int player;
    int slot;
    int damage;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                Ov020_GetSlot(player, slot)->faceUp != 0) {
            if (effect->id == 0x138d) {
                damage = Ov020_GetSlotAttack(player, slot);
            } else {
                damage = 1000;
            }
            Ov020_BeginEventGroup();
            Ov020_TryDestroyFirstTarget(effect);
            Ov020_DealEffectDamage(effect, 1 - effect->player, damage);
            Ov020_DealEffectDamage(effect, effect->player, damage);
            Ov020_EndEventGroup();
        }
    }
    return 0;
}
