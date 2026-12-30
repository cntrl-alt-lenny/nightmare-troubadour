#include "../game/ov020_prediction.h"
#include "../game/ov020_core.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_shared.h"

extern int func_ov020_02246e48(int player);
extern int func_ov020_0223aa8c(int player, int copy);
extern int func_ov020_02244bbc(int player, int level, int cardId);
extern int func_ov020_0224545c(int player, int cardId, int faceUp, int arg3);
extern int func_ov020_0224464c(int player, int copy);
extern int func_ov020_022447a4(int player, int cardId, int mode, int chosenCount, u16 *chosen);
extern void func_ov020_022470cc(int player);
extern int func_ov020_02247008(int player, int id, int position, int tributeCount, u16 *tributes);
extern int func_ov020_02246e90(int player);
extern int Ov020_CountMonsters(int player);
extern void func_ov020_022471b4(Ov020Slot (*backup)[5], int player);

int func_ov020_02246b30(int player, int tributeFilter) {
    Ov020Slot backup[2][5];
    Ov020CardStats stats;
    u16 tributes[4];
    u32 handIndex;
    int bestIndex = -1;
    int bestDamage = func_ov020_02246e48(player);
    u32 bestLosses = data_ov020_0227d478.unk18;
    int valid;
    int chosen;
    int better;
    int id;
    int slot;
    int tributeCount;
    int damage;
    int packed;

    handIndex = 0;
    if (handIndex < gOv020_HandCounts[player & 1].value) do {
        id = gOv020_Duel.players[player & 1].hand[handIndex].id;
        if (!(func_ov020_0223aa8c(player, gOv020_Duel.players[player & 1].hand[handIndex].index * 2 +
                gOv020_Duel.players[player & 1].hand[handIndex].player) & 0x10)) {
            continue;
        }
        if (func_ov020_02244bbc(player, 2, (u16)id) != 0) {
            continue;
        }
        if (func_ov020_0224545c(player, id, 0, 0) == 1) {
            continue;
        }
        tributeCount = func_ov020_0224464c(player, gOv020_Duel.players[player & 1].hand[handIndex].index * 2 +
                gOv020_Duel.players[player & 1].hand[handIndex].player);
        valid = 1;
        if (tributeFilter == (tributeCount == 0)) {
            continue;
        }
        for (chosen = 0; chosen < tributeCount; chosen++) {
            packed = func_ov020_022447a4(player, id, 0, chosen, tributes);
            if (packed < 0) {
                valid = 0;
                break;
            }
            tributes[chosen] = packed;
        }
        if (!valid) {
            continue;
        }
        better = 0;
        Ov020_AiSaveMonsterRows(backup, player);
        func_ov020_022470cc(player);
        slot = func_ov020_02247008(player, id, 0, tributeCount, tributes);
        if (slot >= 0) {
            Ov020_ComputeCardStats(player, slot, &stats);
        }
        damage = func_ov020_02246e90(player);
        data_ov020_0227d478.unk1c = Ov020_CountMonsters(player);
        data_ov020_0227d478.unk20 = Ov020_CountMonsters(1 - player);
        func_ov020_022471b4(backup, player);
        if (slot >= 0 && stats.attack >= 900 && data_ov020_0227d478.unk24[slot] != 0) {
            if (bestDamage < damage) {
                better = 1;
            }
            if (damage == bestDamage && bestLosses < data_ov020_0227d478.unk18) {
                if (data_ov020_0227d478.unk1c != 0) {
                    better = 1;
                }
            }
            if (better) {
                bestDamage = damage;
                bestLosses = data_ov020_0227d478.unk18;
                bestIndex = handIndex;
            }
        }
    } while (++handIndex < gOv020_Duel.players[player & 1].handCount);
    return bestIndex;
}
