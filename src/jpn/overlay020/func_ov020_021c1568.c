#include "../game/ov020_player.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int func_ov020_021c1568(int tributingPlayer, int player, int slot) {
    switch (Ov020_GetSlot(player, slot)->card.id) {
    case 0x1422:
    case 0x14f8:
    case 0x14f9:
    case 0x154f:
    case 0x1550:
    case 0x1551:
    case 0x1670:
    case 0x1671:
    case 0x1672:
        return 0;
    }
    return Ov020_CanTribute(tributingPlayer, player, slot);
}
