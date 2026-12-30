#include "../game/ov020_player_fields.h"

extern int func_ov020_021c250c(int player, int cardId);

int func_ov020_02242608(int player) {
    if (gOv020_HandCounts[player & 1].value > 6) {
        return 1;
    }
    return func_ov020_021c250c(player, 0x1387) == 0;
}
