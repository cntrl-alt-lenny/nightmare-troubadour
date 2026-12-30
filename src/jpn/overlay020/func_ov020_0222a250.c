#include "../game/ov020_duel_info.h"

extern int Ov020_CountCardsInArea(int player, int area);

int func_ov020_0222a250(int player, int area) {
    if (Ov020_CountCardsInArea(player, area) != 0) {
        switch (area) {
        case 13:
            break;
        case 12:
            if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
                break;
            }
            /* fall through */
        case 14:
        case 15:
            return 2;
        }
    }
    return 0;
}
