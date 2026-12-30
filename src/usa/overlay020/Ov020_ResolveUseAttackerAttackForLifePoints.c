#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_QueueGainLifePoints(int player, int amount);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveUseAttackerAttackForLifePoints(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int packed;
    int side;
    int index;

    if (gOv020_Duel.flags & 1) {
        return 0;
    }
    if (!((gOv020_Duel.flags >> 1) & 1)) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0)) {
        packed = Ov020_GetTargetSlot(effect, 0);
        side = (u8)packed;
        index = (u8)((u16)packed >> 8);
        if (Ov020_GetSlot(side, index)->faceUp) {
            switch (effect->id) {
            case 0x1380:
                Ov020_QueueGainLifePoints(effect->player, Ov020_GetSlotAttack(side, index));
                break;
            case 0x1404:
                Ov020_QueueCommand((side ? 0x8000 : 0) | 0x1f, index, 0, 0);
                Ov020_DealEffectDamage(effect, side, Ov020_GetSlotAttack(side, index));
                break;
            case 0x176a:
                Ov020_QueueCommand((side ? 0x8000 : 0) | 0x1f, index, 0, 0);
                Ov020_QueueGainLifePoints(effect->player, Ov020_GetSlotAttack(side, index));
                break;
            }
        }
    }
    return 0;
}
