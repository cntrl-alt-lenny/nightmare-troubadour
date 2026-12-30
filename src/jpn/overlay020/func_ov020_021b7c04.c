#include "../game/ov020_duel_info.h"
#include "../game/ov020_list.h"
#include "../game/ov020_list_entries.h"

extern int Ov020_IsCardVisible(int player, int loc, int idx);

int func_ov020_021b7c04(int index) {
    int player = gOv020_CardListCards[index].player;

    if (gOv020_CardList.mode == 4 && player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        if (Ov020_IsCardVisible(player, 15, index) == 0) {
            return 0;
        }
    }
    if (gOv020_CardList.mode == 0x49) {
        return 0;
    }
    return gOv020_CardListCards[index].id;
}
