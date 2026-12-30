#include "../game/ov020_turn_view.h"

extern int func_ov020_021c250c(int player, int cardId);
extern int Ov020_CountActiveCards(int id);

int func_ov020_021c3cac(int player) {
    if (func_ov020_021c250c(1 - player, 0x137b) > 0) {
        return 1;
    }
    if (Ov020_CountActiveCards(0x1340) > 0) {
        return 1;
    }
    if (player == data_ov020_0227fc6c.turnPlayer) {
        if (Ov020_CountActiveCards(0x135e) > 0) {
            return 1;
        }
    }
    return 0;
}
