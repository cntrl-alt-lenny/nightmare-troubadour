#include "../game/ov020_display_commands.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c4a60(int player, int slot);
extern int func_ov020_021c23c8(int player, int cardId);
extern unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);

int func_ov020_02232c74(int turnPlayer) {
    int player;
    int slot;
    int mask;

    if (data_ov020_0227f9cc.scanIndex != 0) {
        return 1;
    }
    if (Ov020_CountActiveCards(0x13f8) != 0) {
        mask = 0;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_GetSlot(player, slot)->card.id != 0 && Ov020_GetSlot(player, slot)->faceUp != 0
                        && func_ov020_021c4a60(player, slot) <= 3
                        && ((Ov020_GetSlot(player, slot)->flags >> 16) & 1)) {
                    mask |= 1 << (slot + player * 16);
                }
            }
        }
        if (mask != 0) {
            int source = 1 - turnPlayer;

            if (func_ov020_021c23c8(source, 0x13f8) == 0) {
                source = turnPlayer;
            }
            Ov020_QueueShowActiveCardEffects(-1, 0x13f8);
            Ov020_DestroySlotsBySourceCardId(source, 0x13f8, mask);
            data_ov020_0227f9cc.scanIndex++;
            return 0;
        }
    }
    return 1;
}
