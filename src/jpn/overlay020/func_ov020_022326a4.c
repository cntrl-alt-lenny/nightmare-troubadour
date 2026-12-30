#include "../game/ov020_events.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_022326a4(int turnPlayer) {
    while (data_ov020_0227f9cc.scanIndex < 2) {
        int player = turnPlayer ^ data_ov020_0227f9cc.scanIndex;
        int copy = Ov020_GetSlotEffectValue(player, 0xb, 0x1466);

        if (copy > 0) {
            if ((((u16)Ov020_FindCard(copy) >> 8) & 0xff) == 0xe) {
                func_ov020_021de258((((unsigned int)player << 31) & 0x80000000) | 0xa4e1466, (u16)copy, 0);
            }
            Ov020_QueueRemoveSlotEffect(player, 0xb, 0x1466, 0);
            return 0;
        }
        data_ov020_0227f9cc.scanIndex++;
    }
    return 1;
}
