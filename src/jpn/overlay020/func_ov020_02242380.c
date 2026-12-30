#include "../game/ov020_player_fields.h"

extern int func_ov020_021c23c8(int player, int cardId);

int func_ov020_02242380(int player) {
    if (gOv020_HandCounts[player & 1].value > 6) {
        return 1;
    }
    return func_ov020_021c23c8(player, 0x1387) == 0;
}
