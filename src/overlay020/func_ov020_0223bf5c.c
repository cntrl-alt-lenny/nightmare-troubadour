#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);

int func_ov020_0223bf5c(int player, int area, int index) {
    int slot;

    if (player == data_ov020_0228204c.requestPlayer) {
        slot = area + index;
        if (slot <= 4) {
            if (Ov020_CanAttackMonster(1 - player, data_ov020_02282a4c.unk5e, player, slot, 1) != 0) {
                return 0x800;
            }
        }
    }
    return 0;
}
