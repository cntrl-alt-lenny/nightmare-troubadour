#include "game/ov020_player.h"
#include "game/ov020_request_values.h"
#include "game/ov020_turn_view.h"

int func_ov020_0223bfc8(int player, int area, int index) {
    if (player == data_ov020_0228204c.requestPlayer) {
        int slot = area + index;

        if (slot <= 10) {
            if (Ov020_GetSlot(player, slot)->card.id == 0) {
                return 0;
            }
            return data_ov020_02282a4c.requestValues[1] == (u16)((u8)player | ((u8)slot << 8)) ? 0 : 0x800;
        }
    }
    return 0;
}
