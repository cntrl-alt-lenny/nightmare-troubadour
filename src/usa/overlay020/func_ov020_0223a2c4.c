#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_0223a2c4(int player, int area, int index) {
    int slot = area + index;

    if (slot <= 4 && Ov020_CanTribute(data_ov020_0227fc6c.requestPlayer, player, slot) != 0) {
        if (data_ov020_0228066c.replyValues[2] != (u16)((u8)player | ((u8)slot << 8))) {
            return 0x800;
        }
    }
    return 0;
}
