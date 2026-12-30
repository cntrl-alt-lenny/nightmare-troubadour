#include "game/ov020_effect.h"

extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveEnemyController(Ov020Effect *effect) {
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            switch (effect->targets[2]) {
            case 1:
                Ov020_TryChangePosition(effect, player, slot, 0, 1);
                return 0;
            case 2:
                Ov020_QueueAddSlotEffect(player, slot, effect->id, 1, effect->player);
                return 0;
            }
        }
    }
    return 0;
}
