#include "game/ov020_duel.h"

extern u32 Card_GetIcon(int id);
extern int func_ov020_021c98ec(int player, int slot, int otherPlayer, int otherSlot);
extern int func_ov020_021c7238(int player, int slot, int otherPlayer, int otherSlot);

int func_ov020_021c7000(int player, int slot, int otherPlayer, int otherSlot) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_022821f4[index];
        int sourceSlot;
        int pair = data_ov020_022821f4[index].pair;
        int sourcePlayer = (u8)pair;

        sourceSlot = (u8)((u16)pair >> 8);
        index = node->next;
        switch (node->kind) {
        case 10:
        case 11:
        case 12:
        case 13:
            if (otherPlayer == sourcePlayer && otherSlot == sourceSlot) {
                return 1;
            }
            break;
        case 6:
        case 7:
            if (otherPlayer == sourcePlayer && otherSlot == sourceSlot) {
                switch (Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id) {
                case 0x1280:
                case 0x128a:
                case 0x1743:
                    return 4;
                case 0xff9:
                    return 5;
                }
                if (Card_GetIcon(Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id) == 4) {
                    return 2;
                }
                return 6;
            }
            break;
        }
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        if (otherSlot == 10 && slot <= 4 && Ov020_GetSlot(otherPlayer, otherSlot)->faceUp != 0) {
            if (func_ov020_021c98ec(otherPlayer, otherSlot, player, slot) != 0) {
                return 3;
            }
        }
        if (func_ov020_021c7238(player, slot, otherPlayer, otherSlot) != 0) {
            return 5;
        }
    }
    return 0;
}
