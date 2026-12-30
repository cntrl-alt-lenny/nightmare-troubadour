#include "../game/ov020_events.h"

typedef unsigned int u32;

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02232960(int turnPlayer) {
    if (Ov020_SlotHasEffect(turnPlayer, 0xb, 0x13f5)) {
        func_ov020_021de258((((unsigned int)turnPlayer << 31) & 0x80000000) | 0xa4e13f5, 0, 0);
        Ov020_QueueRemoveSlotEffect(turnPlayer, 0xb, 0x13f5, 0);
        return 0;
    }
    return 1;
}
