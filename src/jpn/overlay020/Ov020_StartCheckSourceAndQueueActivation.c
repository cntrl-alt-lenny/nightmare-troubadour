#include "../game/ov020_effect.h"

extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov020_StartCheckSourceAndQueueActivation(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 location = Ov020_FindCard(effect->eventCopy);

    if (effect->player == (u8)location && effect->slot == (u8)((u16)location >> 8)) {
        if ((u16)(location >> 16) == 0xffff) {
            Ov020_QueueSetSlotFlag(effect->player, effect->slot - 5, 4, 1);
        } else {
            Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 1);
        }
    }
    return 1;
}
