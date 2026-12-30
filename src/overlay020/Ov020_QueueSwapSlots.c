#include "game/ov020_player.h"

extern void Ov020_UnlinkViserDesOnControlChange(u16 a, u16 b);
extern void Ov020_TriggerControlChangeEffects(int a, int b);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueSwapSlots(int player, u16 first, u16 second) {
    u16 firstId = Ov020_GetSlot(first & 0xff, (first >> 8) & 0xff)->card.id;
    u16 secondId = Ov020_GetSlot(second & 0xff, (second >> 8) & 0xff)->card.id;

    if (firstId == 0 || secondId == 0) {
        return;
    }
    Ov020_UnlinkViserDesOnControlChange(first, second);
    Ov020_UnlinkViserDesOnControlChange(second, first);
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x3d), first, second, 0);
    Ov020_TriggerControlChangeEffects(first, second);
    Ov020_TriggerControlChangeEffects(second, first);
}
