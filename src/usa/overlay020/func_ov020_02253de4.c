#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224464c(int player, int copy);
extern int func_ov020_021c7ec0(int player);
extern int func_ov020_022447a4(int player, int id, int mode, int chosen, u16 *tributes);
extern int func_ov020_02253f54(int player, int slot);
extern void func_ov020_0223f0ec(int player, int slot);
extern int Ov020_StartSelectedSummon(int choice, int special, int option);

int func_ov020_02253de4(int player, int handIndex, int setMonster) {
    u16 tributes[4];
    int id;
    int i;
    int tributeCount;
    int tribute;
    int slot;

    id = gOv020_Duel.players[player & 1].hand[handIndex].id;
    tributeCount = func_ov020_0224464c(player,
            gOv020_Duel.players[player & 1].hand[handIndex].player +
                    gOv020_Duel.players[player & 1].hand[handIndex].index * 2);
    if (func_ov020_021c7ec0(player) == 0) {
        setMonster = 1;
    }
    for (i = 0; i < tributeCount; i++) {
        tribute = func_ov020_022447a4(player, id, 0, i, tributes);
        if (tribute == -1) {
            return -1;
        }
        if (player == (u8)tribute) {
            slot = ((u16)tribute >> 8) & 0xff;
            if (func_ov020_02253f54(player, slot) != 0) {
                func_ov020_0223f0ec(player, slot);
                return 0;
            }
        }
        tributes[i] = tribute;
    }
    data_ov020_0227fc6c.selectionPlayer = player;
    data_ov020_0227fc6c.selectedPlayer = player;
    data_ov020_0227fc6c.selectedCopy = gOv020_Duel.players[player & 1].hand[handIndex].player +
            gOv020_Duel.players[player & 1].hand[handIndex].index * 2;
    Ov020_StartSelectedSummon(setMonster == 0, 0, 1);
    return 1;
}
