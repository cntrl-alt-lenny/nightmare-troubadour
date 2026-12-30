#include "../game/ov020_slot_stats.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_effects.h"

/* Tries to add the ATK of the targeted monster to that of the attacked one. */
int Ov020_ResolveCoveringFire(Ov020Effect *effect, Ov020Effect *context) {
    int battlePlayer = BATTLE.other;
    int battleSlot = BATTLE.otherSlot;
    int packed, player, slot;

    if (Ov020_RunCanActivateTest(effect, context) == 0) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        packed = Ov020_GetTargetSlot(effect, 0);
        player = packed & 0xff;
        slot = ((u16)packed >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_TryAddSlotEffect(effect, battlePlayer, battleSlot, effect->id, 4,
                    (u16)Ov020_GetSlotAttack(player, slot));
        }
    }
    return 0;
}
