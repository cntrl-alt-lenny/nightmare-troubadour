#include "game/ov020_card_word.h"
#include "game/ov020_list.h"

extern void func_ov020_021bbe28(void *dst, int size);
extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern int func_ov020_0224541c(int player, int card, int filter, int limit);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021b9ef0(int player, int mode, int card, int filter) {
    gOv020_CardList.player = player;
    gOv020_CardList.mode = mode;
    gOv020_CardList.chosen = 0;
    func_ov020_021bbe28(gOv020_CardListCards, 0x200);
    func_ov020_021bbe28(gOv020_CardListAreas, 0x100);
    if (mode >= 6 && gOv020_PlayerTypes[player] == 1) {
        if (mode == 6 || mode == 0x49) {
            Ov020_AiChooseOneListCard(player, (u16)card, (u16)filter);
        } else if (mode > 6 && mode <= 0x26) {
            func_ov020_0224541c(player, (u16)card, (u16)filter, mode - 6);
        } else if (mode > 0x27 && mode <= 0x47) {
            func_ov020_0224541c(player, (u16)card, (u16)filter, mode - 0x27);
        }
    } else {
        Ov020_CountListableCards(player, card, filter);
        Ov020_StartScreenCommand(0x32, player, mode, 0);
    }
}
