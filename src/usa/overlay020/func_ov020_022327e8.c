#include "../game/ov020_events.h"
#include "../game/ov020_turn_view.h"

/* Defined with three parameters, but this caller passes a fourth argument. */
extern int func_ov020_021ba0e8(int player, int slot, int effectId, int value);
extern void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);

int func_ov020_022327e8(int turnPlayer) {
    while (data_ov020_0227fc6c.scanIndex < 2) {
        int player = turnPlayer ^ data_ov020_0227fc6c.scanIndex;
        int copy = func_ov020_021ba0e8(player, 0xb, 0x14e2, 1);

        if (copy > 0) {
            func_ov020_021de420((((unsigned int)player << 31) & 0x80000000) | 0xa5014e2, (u16)copy, 0);
            Ov020_QueueUpdateEffectNodeToClear(player, 0xb, 0x14e2, copy);
            return 0;
        }
        data_ov020_0227fc6c.scanIndex++;
    }
    return 1;
}
