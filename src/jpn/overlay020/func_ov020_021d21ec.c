#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d21ec(int player, u32 mask) {
    int i;
    int count = 0;
    u32 seed = data_ov020_0227f9cc.randomSeed;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(player, i)->card.id != 0 && Ov020_GetSlot(player, i)->faceUp == 0 &&
                Ov020_GetSlot(player, i)->battlePosition != 0) {
            count++;
        } else {
            mask &= ~(1 << i);
        }
    }
    if (count > 1) {
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x47), (u16)seed, (u16)(seed >> 16), (u16)mask);
    }
}
