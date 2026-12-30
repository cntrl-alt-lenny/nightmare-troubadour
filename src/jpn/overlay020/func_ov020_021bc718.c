#include "../game/ov020_player.h"

extern u32 Card_GetKind(int id);
extern int func_ov020_021bc7c0(int player, int slot);

int func_ov020_021bc718(int player, int slot) {
    int kind = Card_GetKind(Ov020_GetSlot(player, slot)->card.id);

    switch (kind) {
    case 0:
    case 9:
    case 13:
        return 1;
    case 14:
        return func_ov020_021bc7c0(player, slot) == 0;
    default:
        return 0;
    }
}
