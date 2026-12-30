#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_02282a4c data_ov020_02282a4c;
extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_0223c424(int player, int area, int index) {
    int slot = area + index;

    if (slot <= 4 && Ov020_CanTribute(data_ov020_0228204c.unka50, player, slot) != 0) {
        if (data_ov020_02282a4c.unk70 != (u16)((u8)player | ((u8)slot << 8))) {
            return 0x800;
        }
    }
    return 0;
}
