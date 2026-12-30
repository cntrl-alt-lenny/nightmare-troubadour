#include "../game/ov020_player.h"

extern int func_ov020_021c0cdc(int cardId);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021bc904(int player, int slot);

int func_ov020_021be394(int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;
    int result = 0;

    if (id == 0) {
        return result;
    }
    if (slot >= 5) {
        return result;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return result;
    }
    if (((Ov020_GetSlot(player, slot)->flags >> 5) & 1) == 0) {
        switch (id) {
        case 0x12a8:
        case 0x13cd:
        case 0x1706:
        case 0x1709:
            if (func_ov020_021c0cdc(0x10f4) != 0) {
                if (((Ov020_GetSlot(player, slot)->flags >> 5) & 1) == 0) {
                    return 3;
                }
            }
            break;
        case 0x181a:
            result = 2;
            break;
        }
    }
    if (Ov020_CountActiveCards(0x1667) != 0) {
        if (func_ov020_021bc904(player, slot) == 0) {
            return 3;
        }
    }
    return result;
}
