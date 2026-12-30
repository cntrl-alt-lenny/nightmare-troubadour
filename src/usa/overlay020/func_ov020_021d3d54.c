#include "../game/ov020_player.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d3d54(int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return;
    }
    Ov020_QueueCommand((player ? 0x8000 : 0) | 0x34, slot,
            Ov020_GetSlot(player, slot)->faceUp == 0, 4);
}
