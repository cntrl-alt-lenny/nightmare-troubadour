#include "../game/ov020_slot_stats.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int func_ov020_021c0254(int player, int slot, int a);

int func_ov020_02231040(int player) {
    int slot;

    if (data_ov020_0227fc6c.phase != 3) {
        if (Ov020_CanStillEnterBattlePhase(player) == 0) {
            return 1;
        }
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x15ff) != 0) {
        switch (Ov020_GetSlotEffectValue(1 - player, 0xb, 0x15ff)) {
        case -1:
        case 1:
            for (slot = 0; slot < 5; slot++) {
                if (func_ov020_021c0254(player, slot, 1) != 0) {
                    return 0;
                }
            }
            break;
        case 0:
            break;
        }
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x1669) != 0) {
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021c0254(player, slot, 1) != 0) {
                return 0;
            }
        }
    }
    for (slot = 0; slot < 5; slot++) {
        if (Ov020_IsCardActiveAt(player, slot, 0x16bf) != 0) {
            if (func_ov020_021c0254(player, slot, 1) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
