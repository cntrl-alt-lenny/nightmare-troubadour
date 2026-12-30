#include "../game/ov020_player.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetIcon(int id);

int func_ov020_021bdc08(int player, int slot, int cardId) {
    if (cardId == 0) {
        return 0;
    }
    if (slot >= 5 && slot < 10) {
        if (Card_IsMonster(cardId)) {
            return 1;
        }
    }
    if (Card_GetIcon(cardId) == 3) {
        if (slot <= 4) {
            return 0;
        }
        if (slot > 10) {
            return 1;
        }
        return Ov020_GetSlot(player, slot)->faceUp != 0;
    }
    switch (cardId) {
    case 0x1231:
    case 0x1238:
    case 0x13ea:
    case 0x1514:
        if (slot >= 5 && slot < 10) {
            if (Ov020_GetSlot(player, slot)->faceUp) {
                if (!((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) {
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
