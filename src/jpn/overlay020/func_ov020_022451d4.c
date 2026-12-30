#include "../game/ov020_duel.h"

extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c1c68(int player);
extern int func_ov020_021c0b98(int cardId);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_AiHasCardInHandOrField(int player, int cardId);
extern int func_ov020_022456dc(int cardId);

int func_ov020_022451d4(int player, int cardId, int faceUp, int arg3) {
    if (Ov020_CountActiveCards(0x135d) > 0) {
        faceUp = 1;
    }
    switch (cardId) {
    case 0x119a:
    case 0x128a:
    case 0x128e:
    case 0x1293:
    case 0x1334:
    case 0x1341:
    case 0x14c6:
    case 0x1617:
    case 0x170c:
        if (arg3 == 0 && faceUp == 0) {
            return 0;
        }
        break;
    case 0xfb6:
    case 0x101e:
    case 0x11a6:
    case 0x12bb:
    case 0x139c:
    case 0x13ad:
    case 0x144d:
    case 0x148c:
    case 0x14cb:
    case 0x15da:
    case 0x1694:
        if (faceUp == 0) {
            return 0;
        }
        break;
    case 0x1281:
    case 0x1284:
        if (func_ov020_021c1c68(1 - player) != 0) {
            return 0;
        }
        break;
    case 0x12a8:
    case 0x13cd:
    case 0x1706:
    case 0x1709:
        if (faceUp == 0 && func_ov020_021c0b98(0x10f4) != 0) {
            return 0;
        }
        break;
    case 0x13a7:
        if (gOv020_Duel.players[player & 1].lifePoints > 2000) {
            return 0;
        }
        break;
    case 0x147a:
        if (Ov020_CountFaceUpCardsOf(player, 0x146f) == 0) {
            return 1;
        }
        break;
    case 0x118a:
        if (Ov020_AiHasCardInHandOrField(player, 0x142a) != 0) {
            return 0;
        }
        break;
    case 0x14ac:
        if (arg3 == 0 && func_ov020_021c1c68(1 - player) != 0) {
            return 0;
        }
        break;
    case 0x129a:
    case 0x1639:
    case 0x1743:
    case 0x1829:
        return 0;
    }
    if (faceUp == 0 && func_ov020_022456dc(cardId) != 0) {
        return 1;
    }
    return -1;
}
