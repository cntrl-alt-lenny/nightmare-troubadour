#include "../game/ov020_player.h"

extern u32 Card_GetAttribute(int id);

int func_ov020_021c1340(int summoner, int id, int player, int slot) {
    if (((Ov020_GetSlot(player, slot)->flags >> 5) & 1) == 0) {
        if (player == summoner || Ov020_GetSlot(player, slot)->faceUp != 0) {
            switch (Ov020_GetSlot(player, slot)->card.id) {
            case 0x1521:
            case 0x1798:
            case 0x17e8:
            case 0x17e9:
            case 0x1873:
            case 0x1874:
                return Card_GetAttribute(id) ==
                        Card_GetAttribute(Ov020_GetSlot(player, slot)->card.id);
            }
        }
    }
    return 0;
}
