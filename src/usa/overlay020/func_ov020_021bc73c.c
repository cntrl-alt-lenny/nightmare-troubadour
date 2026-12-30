#include "../game/ov020_player.h"

extern int Ov020_IsTrapMonster(int player, int slot);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Card_GetAttack(int id);

int func_ov020_021bc73c(int player, int slot, int mode) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    switch (id) {
    case 0x1472:
        if (slot >= 5 || Ov020_IsTrapMonster(player, slot)) {
            return 0x640;
        }
        break;
    case 0x172f:
        if (slot >= 5 || Ov020_IsTrapMonster(player, slot)) {
            return 0x708;
        }
        break;
    case 0x18c5:
        if (slot < 5 && mode != 1) {
            int count = Ov020_CountInGraveByExactId(player, 0xfbe);
            return count * 1000 + Ov020_CountInGraveByExactId(player, 0x18c5) * 1000;
        }
        break;
    }
    return Card_GetAttack(id);
}
