#include "../game/ov020_slot_stats.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021db984(int player, u16 a, int b);

int func_ov020_022356d4(int player) {
    while (data_ov020_0227f9cc.scanIndex <= 4) {
        int slot = data_ov020_0227f9cc.scanIndex;
        int id = Ov020_GetSlot(player, slot)->card.id;
        if (Ov020_IsCardActiveAt(player, slot, 0x13b2) != 0
                && Ov020_SlotHasEffectKind(player, slot, 0x13b2, 2) != 0) {
            func_ov020_021db984(player, id, slot);
            Ov020_QueueAddSlotEffect(player, slot, id, 3, 1);
            data_ov020_0227f9cc.scanIndex++;
            return 0;
        }
        data_ov020_0227f9cc.scanIndex++;
    }
    return 1;
}
