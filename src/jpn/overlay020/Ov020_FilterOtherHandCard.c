#include "../game/ov020_turn_view.h"

int Ov020_FilterOtherHandCard(int player, int area, int unusedIndex) {
    if (player != data_ov020_0227f9cc.requestPlayer && area == 11) {
        return 0x800;
    }
    return 0;
}
