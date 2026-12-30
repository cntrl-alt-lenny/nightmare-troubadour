#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect.h"

extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);
extern int func_ov020_021c4b94(int player, int slot);

int Ov020_TributeOwnSlot(int player, int slot) {
    Ov020Effect effect = {0};
    u32 mask = 1 << (slot + player * 16);

    effect.player = player;
    if (mask & Ov020_MoveSlotsByEffect(&effect, mask, 0xe, 0x1000)) {
        if (func_ov020_021c4b94(player, slot) == 1) {
            Ov020_QueueAddPlayerEffect(player, 0x14e2, 2, 0);
        }
        return 1;
    }
    return 0;
}
