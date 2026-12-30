#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_CountActiveCards(int id);

int func_ov020_021c5d68(int player) {
    if (func_ov020_021c45c8(1 - player, 0x137b) > 0) {
        return 1;
    }
    if (Ov020_CountActiveCards(0x1340) > 0) {
        return 1;
    }
    if (player == data_ov020_0228204c.turnPlayer) {
        if (Ov020_CountActiveCards(0x135e) > 0) {
            return 1;
        }
    }
    return 0;
}
