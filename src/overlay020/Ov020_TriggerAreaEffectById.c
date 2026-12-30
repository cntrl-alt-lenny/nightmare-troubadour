#include "game/ov020_events.h"

extern int func_ov020_021e04ec(unsigned int command, int a, int b);

int Ov020_TriggerAreaEffectById(int player, u32 cardId) {
    func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x500000 | (cardId & 0xffff), 0, 0);
    return 0;
}
