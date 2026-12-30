#include "../game/ov020_battle.h"

extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsToken(int id);

int Ov020_CanActivateBlastHeldByATribute(Ov020Effect *effect, Ov020Effect *unusedContext) {
    u32 id;

    if (effect->event != 0x12) {
        return 0;
    }
    if (gOv020_Battle.player != 1 - effect->player) {
        return 0;
    }
    id = Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->card.id;
    if (id == 0) {
        return 0;
    }
    if (Card_IsSpecialSummonOnly(id) == 0 && Card_IsToken(id) == 0) {
        if (Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->card.marked) {
            return 1;
        }
    }
    return 0;
}
