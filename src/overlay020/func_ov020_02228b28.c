#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;

extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_02228b28(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.turnPlayer ^ pass;
        for (slot = 5; slot < 10; slot++) {
            if (func_ov020_021c4a40(player, slot, 0x1624) &&
                Ov020_GetSlotSpellCounterCount(player, slot) == 0) {
                Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
