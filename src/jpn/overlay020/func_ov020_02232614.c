#include "../game/ov020_events.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02232614(int turnPlayer) {
    int i;

    for (i = 0; i < 2; i++) {
        int player = turnPlayer ^ i;
        int copy = Ov020_GetSlotEffectValue(player, 0xb, 0x16f9);

        if (copy > 0) {
            func_ov020_021de258((((unsigned int)player << 31) & 0x80000000) | 0xa4e16f9, (u16)copy, 0);
            Ov020_QueueRemoveSlotEffect(player, 0xb, 0x16f9, 0);
            return 0;
        }
    }
    return 1;
}
