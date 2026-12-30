#include "../game/ov020_core.h"
#include "../game/ov020_duel.h"

extern int func_ov020_021c1c68(int player);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Card_GetFlipKind(int id);
extern int func_ov020_02245b64(int player, int attack, int defense);

int func_ov020_02245784(int player, int slot) {
    Ov020CardStats stats;
    int id = Ov020_GetSlot(player, slot)->card.id;
    int i;
    int found;
    int position;

    switch (id) {
    case 0x1286:
    case 0x1370:
    case 0x1476:
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            return 1;
        }
        break;
    case 0x129a:
    case 0x12a3:
    case 0x1639:
    case 0x1743:
        return 0;
    case 0x13ad:
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            return 0;
        }
        break;
    case 0x13a7:
        if (gOv020_Duel.players[player & 1].lifePoints > 2000) {
            return 0;
        }
        break;
    case 0x1451:
        if (Ov020_GetSlot(player, slot)->faceUp != 0 && func_ov020_021c1c68(1 - player) == 0 &&
            func_ov020_021c1c68(player) > 1) {
            return 1;
        }
        break;
    case 0x147f:
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            found = 0;
            for (i = 0; i <= 4; i++) {
                if (Ov020_GetSlot(1 - player, i)->card.id != 0 &&
                    ((Ov020_GetSlot(1 - player, i)->flags >> 3) & 1)) {
                    found = 1;
                }
            }
            if (found) {
                for (i = 0; i <= 4; i++) {
                    if (Ov020_GetSlot(player, i)->card.id != 0 &&
                        ((Ov020_GetSlot(player, i)->flags >> 3) & 1)) {
                        found = 0;
                    }
                }
                if (found) {
                    return 0;
                }
            }
        }
        break;
    case 0x147a:
        if (Ov020_CountFaceUpCardsOf(player, 0x146f) == 0) {
            return 1;
        }
        break;
    }
    if (Card_GetFlipKind(id) != 0 && Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 1;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        Ov020_ComputeCardStats(player, slot, &stats);
    } else {
        Ov020_GetSlot(player, slot)->faceUp = 1;
        Ov020_ComputeCardStats(player, slot, &stats);
        Ov020_GetSlot(player, slot)->faceUp = 0;
    }
    position = func_ov020_02245b64(player, stats.attack, stats.defense);
    if (position == -1) {
        return -1;
    }
    return position;
}
