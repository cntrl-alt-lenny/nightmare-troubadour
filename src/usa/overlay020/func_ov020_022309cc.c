#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"

extern u32 data_ov020_0227d618[];
extern u32 data_ov020_0227d62c[];

int func_ov020_022309cc(void) {
    u32 copy = gOv020_Battle.snapshot.attackerCopy;
    int target;

    if (copy != Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->card.player +
                    (Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->card.index << 1) ||
        gOv020_Battle.snapshot.attackerCount != data_ov020_0227fc14[copy].count) {
        return 1;
    }
    if (gOv020_Battle.direct == 0) {
        target = gOv020_Battle.otherSlot;
        copy = data_ov020_0227d618[target];
        if (copy != Ov020_GetSlot(gOv020_Battle.other, target)->card.player +
                        (Ov020_GetSlot(gOv020_Battle.other, target)->card.index << 1) ||
            data_ov020_0227d62c[gOv020_Battle.otherSlot] != data_ov020_0227fc14[copy].count) {
            return 1;
        }
    }
    return 0;
}
