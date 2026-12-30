#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

int func_ov020_0223bfc8(int player, int area, int index) {
    if (player == data_ov020_0228204c.requestPlayer) {
        int slot = area + index;

        if (slot <= 10) {
            if (Ov020_GetSlot(player, slot)->card.id == 0) {
                return 0;
            }
            return data_ov020_02282a4c.unk5e == (u16)((u8)player | ((u8)slot << 8)) ? 0 : 0x800;
        }
    }
    return 0;
}
