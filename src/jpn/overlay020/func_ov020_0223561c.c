#include "../game/ov020_events.h"

typedef unsigned int u32;
typedef unsigned short u16;

extern int func_ov020_021b9f80(int player, int slot, int effectId);
extern void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);

int func_ov020_0223561c(int player, int effectId) {
    int value = func_ov020_021b9f80(player, 0xb, effectId);

    if (value >= 0) {
        u32 packed;

        Ov020_QueueUpdateEffectNodeToClear(player, 0xb, effectId, value);
        packed = (((unsigned int)player << 31) & 0x80000000) | (0x44eu << 16);
        packed |= effectId & 0xffff;
        func_ov020_021de258(packed, (u16)value, 0);
        return 0;
    }
    return 1;
}
