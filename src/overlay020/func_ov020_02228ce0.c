#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 effectId;
    u16 kind : 4;
    u16 unk2_4 : 12;
    u16 value;
    u16 next;
} Ov020Node;

extern int func_ov020_02228dc8(Ov020Node *node, void *context);
extern Ov020Node *Ov020_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov020Node *, void *), void *context);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_02228ce0(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.turnPlayer ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            int id = Ov020_GetSlot(player, slot)->card.id;

            if (id == 0x1596 || id == 0x1598) {
                if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                    if (Ov020_FindSlotNodeWhere(player, slot, func_ov020_02228dc8, 0) != 0) {
                        Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
