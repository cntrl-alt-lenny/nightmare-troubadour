#include "../game/ov020_effect.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int Ov020_ResolveNegateAttack(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;
    int player, slot;

    if (Ov020_IsTargetStillThere(effect, 0, 0)) {
        target = Ov020_GetTargetSlot(effect, 0);
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x1a, slot, 1, 0);
        Ov020_QueueCommand((effect->player != 0 ? 0x8000 : 0) | 0x1b, 0, 0, 0);
    }
    return 0;
}
