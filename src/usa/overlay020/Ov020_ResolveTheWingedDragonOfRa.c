#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);

int Ov020_ResolveTheWingedDragonOfRa(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (effect->targets[2]) {
    case 1:
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int packed = Ov020_GetTargetSlot(effect, 0);
            int player = packed & 0xff;
            int slot = ((u16)packed >> 8) & 0xff;

            if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
                Ov020_RemoveSlotFromPlay(effect, player, slot, 2);
            }
        }
        return 0;
    case 2:
        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
                + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
            return 0;
        }
        if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
            return 0;
        }
        Ov020_QueueSetSlotCounter(effect->player, effect->slot, effect->targets[0]);
        return 0;
    }
    return 0;
}
