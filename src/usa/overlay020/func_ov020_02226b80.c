#include "../game/ov020_effects.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_02226c68(Ov020Node *node, void *unusedContext);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_02226b80(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227fc6c.turnPlayer ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            int id = Ov020_GetSlot(player, slot)->card.id;

            if (id == 0x1596 || id == 0x1598) {
                if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                    if (Ov020_FindSlotNodeWhere(player, slot, func_ov020_02226c68, 0) != 0) {
                        Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
