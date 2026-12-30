#include "../game/ov020_events.h"

int Ov020_TriggerAreaEffectById(int player, int cardId) {
    func_ov020_021de258((((unsigned int)player << 31) & 0x80000000) | 0x500000 | (cardId & 0xffff), 0, 0);
    return 0;
}
