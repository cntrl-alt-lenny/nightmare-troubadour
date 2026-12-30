#include "../game/ov020_duel.h"
#include "../game/ov020_list.h"
#include "../game/ov020_list_entries.h"
#include "../game/ov020_player_types.h"

extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern int func_ov020_02243034(int player, int card, int filter, int limit);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_02255098(int kind, int a, int b, int c);

void Ov020_OpenCardList(int player, int mode, int card, int filter) {
    gOv020_CardList.player = player;
    gOv020_CardList.mode = mode;
    gOv020_CardList.chosen = 0;
    Ov020_ClearDuelBytes(gOv020_CardListCards, 0x200);
    Ov020_ClearDuelBytes(gOv020_CardListAreas, 0x100);
    if (mode >= 6 && gOv020_PlayerTypes[player] == 1) {
        if (mode == 6 || mode == 0x49) {
            Ov020_AiChooseOneListCard(player, (u16)card, (u16)filter);
        } else if (mode > 6 && mode <= 0x26) {
            func_ov020_02243034(player, (u16)card, (u16)filter, mode - 6);
        } else if (mode > 0x27 && mode <= 0x47) {
            func_ov020_02243034(player, (u16)card, (u16)filter, mode - 0x27);
        }
    } else {
        Ov020_CountListableCards(player, card, filter);
        func_ov020_02255098(0x32, player, mode, 0);
    }
}
