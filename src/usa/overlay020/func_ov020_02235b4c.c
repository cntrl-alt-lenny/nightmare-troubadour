#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetEquippedSlot(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_QueueGainLifePoints(int side, int amount);

int func_ov020_02235b4c(int player) {
    while (data_ov020_0227fc6c.scanIndex < 5) {
        int slot = data_ov020_0227fc6c.scanIndex + 5;
        int id = Ov020_GetSlot(1 - player, slot)->card.id;
        if (Ov020_IsCardActiveAt(1 - player, slot, 0x1370) != 0) {
            int equipped = Ov020_GetEquippedSlot(1 - player, slot);
            int targetPlayer = (u8)equipped;
            int targetSlot = (u8)((u16)equipped >> 8);
            if (equipped != 0xffff
                    && Ov020_GetSlotLinkKind(targetPlayer, targetSlot, 1 - player, slot) == 10) {
                int amount;
                func_ov020_021dbb4c(1 - player, id, slot);
                amount = (Ov020_GetSlotAttack(targetPlayer, targetSlot) + 1) >> 1;
                Ov020_QueueGainLifePoints(1 - player, amount);
                data_ov020_0227fc6c.scanIndex++;
                return 0;
            }
        }
        data_ov020_0227fc6c.scanIndex++;
    }
    return 1;
}
