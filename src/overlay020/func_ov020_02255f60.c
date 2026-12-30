#include "game/ov020_duel.h"
#include "game/ov020_turn_view.h"

extern int func_ov020_022467ac(int player, int copy);
extern int func_ov020_021c9f7c(int player);
extern int func_ov020_02246904(int player, int id, int mode, int chosen, u16 *tributes);
extern int func_ov020_022560d0(int player, int slot);
extern void func_ov020_0224124c(int player, int slot);
extern int Ov020_StartSelectedSummon(int choice, int special, int option);

int func_ov020_02255f60(int player, int handIndex, int setMonster) {
    u16 tributes[4];
    int id;
    int i;
    int tributeCount;
    int tribute;
    int slot;

    id = gOv020_Duel.players[player & 1].hand[handIndex].id;
    tributeCount = func_ov020_022467ac(player,
            gOv020_Duel.players[player & 1].hand[handIndex].player +
                    gOv020_Duel.players[player & 1].hand[handIndex].index * 2);
    if (func_ov020_021c9f7c(player) == 0) {
        setMonster = 1;
    }
    for (i = 0; i < tributeCount; i++) {
        tribute = func_ov020_02246904(player, id, 0, i, tributes);
        if (tribute == -1) {
            return -1;
        }
        if (player == (u8)tribute) {
            slot = ((u16)tribute >> 8) & 0xff;
            if (func_ov020_022560d0(player, slot) != 0) {
                func_ov020_0224124c(player, slot);
                return 0;
            }
        }
        tributes[i] = tribute;
    }
    data_ov020_0228204c.selectionPlayer = player;
    data_ov020_0228204c.selectedPlayer = player;
    data_ov020_0228204c.selectedCopy = gOv020_Duel.players[player & 1].hand[handIndex].player +
            gOv020_Duel.players[player & 1].hand[handIndex].index * 2;
    Ov020_StartSelectedSummon(setMonster == 0, 0, 1);
    return 1;
}
