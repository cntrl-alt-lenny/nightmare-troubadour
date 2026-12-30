#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_GetFlipKind(int id);
extern int func_ov020_0223a804(int player, int copy);
extern void func_ov020_02229cb0(int player, int slot, int index, int action);
extern u32 Card_GetLevel(int id);
extern int Ov020_AiChooseHandMonsterPosition(int player, int cardId, int faceUp, int defaultPosition);
extern int Card_IsMonster(int id);

void func_ov020_0224b6d4(int player) {
    u32 i;
    int id;
    int mask;
    int setMonster;

    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            if (Card_GetFlipKind(gOv020_Duel.players[player & 1].hand[i].id)) {
                if (func_ov020_0223a804(player,
                        gOv020_Duel.players[player & 1].hand[i].player +
                        gOv020_Duel.players[player & 1].hand[i].index * 2) & 0x40) {
                    func_ov020_02229cb0(player, 11, i, 6);
                    return;
                }
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            id = gOv020_Duel.players[player & 1].hand[i].id;
            if ((int)Card_GetLevel(id) >= 5) {
                mask = func_ov020_0223a804(player,
                        gOv020_Duel.players[player & 1].hand[i].player +
                        gOv020_Duel.players[player & 1].hand[i].index * 2);
                if (mask) {
                    setMonster = Ov020_AiChooseHandMonsterPosition(player, id, 0, 0);
                    if (setMonster) {
                        if (!(mask & 0x40)) {
                            setMonster = 0;
                        }
                    }
                    if (!setMonster) {
                        if (!(mask & 0x10)) {
                            setMonster = 1;
                        }
                    }
                    func_ov020_02229cb0(player, 11, i, setMonster ? 6 : 4);
                    return;
                }
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            if (Card_IsMonster(gOv020_Duel.players[player & 1].hand[i].id)) {
                mask = func_ov020_0223a804(player,
                        gOv020_Duel.players[player & 1].hand[i].player +
                        gOv020_Duel.players[player & 1].hand[i].index * 2);
                if (mask) {
                    func_ov020_02229cb0(player, 11, i, (mask & 0x40) ? 6 : 4);
                    return;
                }
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
}
