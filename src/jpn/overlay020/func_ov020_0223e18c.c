#include "../game/ov020_shared.h"

extern int func_ov020_021c4a50(int player, int slot);
extern int func_ov020_021c41d4(int a, int b, int c);
extern u32 Card_GetAttribute(int id);

int func_ov020_0223e18c(int player, int area, int index) {
    u32 card;
    int slot;
    int match;

    if (player != data_ov020_0227d1c0.player) {
        return 0;
    }
    slot = area + index;
    if (slot > 4) {
        return 0;
    }
    card = data_ov020_0227d1c0.card;
    switch (card) {
    case 0x1466:
        match = func_ov020_021c4a50(player, slot) == 3;
        break;
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
        match = func_ov020_021c41d4(player, slot, data_ov020_0227d1c0.unk15 ? 2 : 1);
        break;
    default:
        match = func_ov020_021c41d4(player, slot, Card_GetAttribute(card));
        break;
    }
    return match ? 0x800 : 0;
}
