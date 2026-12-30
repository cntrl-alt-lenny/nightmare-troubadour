#include "../game/ov020_player.h"

extern void func_ov020_021c7f98(int player, int slot, int bit, int enabled);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled) {
    if (enabled == ((Ov020_GetSlot(player, slot)->flags >> bit) & 1)) {
        return;
    }
    func_ov020_021c7f98(player, slot, bit, enabled);
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x29), slot, bit, enabled);
}
