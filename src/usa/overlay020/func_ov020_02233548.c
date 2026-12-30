#include "../game/ov020_events.h"

typedef unsigned int u32;

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02233548(int turnPlayer) {
    int side;

    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        if (Ov020_GetSlotEffectValue(player, 0xb, 0x15b8) >= 0) {
            if (func_ov020_021de420((((u32)player << 31) & 0x80000000) | 0xa5015b8, 0, 0) == 0) {
                Ov020_QueueRemoveSlotEffect(player, 0xb, 0x15b8, 0);
            }
            return 0;
        }
    }
    return 1;
}
