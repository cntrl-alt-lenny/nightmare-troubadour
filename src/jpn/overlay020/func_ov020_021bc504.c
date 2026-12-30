#include "../game/ov020_player.h"

extern int Ov020_IsTrapMonster(int player, int slot);
extern int Card_GetDefence(int id);

int func_ov020_021bc504(int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (Ov020_IsTrapMonster(player, slot) != 0 || slot >= 5) {
        switch (id) {
        case 0x1472:
            return 1800;
        case 0x1636:
            return 3000;
        case 0x172f:
            return 500;
        case 0x1809:
            return 2000;
        }
    }
    return Card_GetDefence(id);
}
