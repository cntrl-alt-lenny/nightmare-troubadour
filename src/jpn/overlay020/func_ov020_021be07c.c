#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c4a50(int player, int slot);

int func_ov020_021be07c(int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 1;
    }
    if (gOv020_Chain.recheckingSlot != 0) {
        return 1;
    }
    if (slot <= 4) {
        if (((Ov020_GetSlot(player, slot)->flags >> 5) & 1) == 0) {
            switch (Ov020_GetSlot(player, slot)->card.id) {
            case 0x1386:
            case 0x1387:
            case 0x1388:
                return 0;
            }
        }
        if (Ov020_CountActiveCards(0x128b) != 0) {
            return func_ov020_021c4a50(player, slot) != 1;
        }
    }
    return 1;
}
