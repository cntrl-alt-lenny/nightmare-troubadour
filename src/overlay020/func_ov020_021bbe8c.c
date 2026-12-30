#include "game/ov020_effects.h"
#include "game/ov020_player.h"

int func_ov020_021bbe8c(Ov020Node *node, int a) {
    int source = node->source;
    int player = (u8)source;
    int slot = (u8)((u16)source >> 8);

    switch (node->kind) {
    case 10:
    case 11:
    case 12:
    case 13:
        if (Ov020_GetSlot(player, slot)->card.id != 0) {
            return 1;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        switch (Ov020_GetSlot(player, slot)->card.id) {
        case 0x1103:
        case 0x137d:
        case 0x17b7:
            if (!((Ov020_GetSlot(player, slot)->flags >> 5) & 1)) {
                return a > 0;
            }
            break;
        case 0x1243:
        case 0x13f0:
        case 0x14b2:
        case 0x14fc:
        case 0x16a2:
            if (!((Ov020_GetSlot(player, slot)->flags >> 5) & 1)) {
                return a >= 0;
            }
            break;
        }
        break;
    }
    return 0;
}
