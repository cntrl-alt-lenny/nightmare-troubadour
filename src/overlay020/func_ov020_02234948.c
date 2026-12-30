#include "game/ov020_turn_view.h"

/* Defined with three parameters, but this caller passes a fourth argument. */
extern int func_ov020_021bc19c(int player, int slot, int effectId, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);

int func_ov020_02234948(int turnPlayer) {
    while (data_ov020_0228204c.scanIndex < 2) {
        int player = turnPlayer ^ data_ov020_0228204c.scanIndex;
        int copy = func_ov020_021bc19c(player, 0xb, 0x14e2, 1);

        if (copy > 0) {
            func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0xa5014e2, (u16)copy, 0);
            Ov020_QueueUpdateEffectNodeToClear(player, 0xb, 0x14e2, copy);
            return 0;
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
