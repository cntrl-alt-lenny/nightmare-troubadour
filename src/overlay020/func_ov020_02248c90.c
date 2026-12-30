#include "game/ov020_duel.h"
#include "game/ov020_player.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_shared.h"

extern int func_ov020_02248fa8(int player);
extern int func_ov020_0223cbec(int player, int copy);
extern int func_ov020_02246d1c(int player, int level, int cardId);
extern int func_ov020_022475bc(int player, int cardId, int faceUp, int arg3);
extern int func_ov020_022467ac(int player, int copy);
extern int func_ov020_02246904(int player, int cardId, int mode, int chosenCount, u16 *chosen);
extern void Ov020_AiSaveMonsterRows(Ov020Slot (*backup)[5], int unusedPlayer);
extern void func_ov020_0224922c(int player);
extern int func_ov020_02249168(int player, int id, int position, int tributeCount, u16 *tributes);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern int func_ov020_02248ff0(int player);
extern int Ov020_CountMonsters(int player);
extern void func_ov020_02249314(Ov020Slot (*backup)[5], int player);

int func_ov020_02248c90(int player, int tributeFilter) {
    Ov020Slot backup[2][5];
    int stats[6];
    u16 tributes[4];
    u32 handIndex;
    int bestIndex = -1;
    int bestDamage = func_ov020_02248fa8(player);
    u32 bestLosses = data_ov020_0227f858.unk18;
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
        if (!(func_ov020_0223cbec(player, gOv020_Duel.players[player & 1].hand[handIndex].index * 2 +
                gOv020_Duel.players[player & 1].hand[handIndex].player) & 0x10)) {
            continue;
        }
        if (func_ov020_02246d1c(player, 2, (u16)id) != 0) {
            continue;
        }
        if (func_ov020_022475bc(player, id, 0, 0) == 1) {
            continue;
        }
        tributeCount = func_ov020_022467ac(player, gOv020_Duel.players[player & 1].hand[handIndex].index * 2 +
                gOv020_Duel.players[player & 1].hand[handIndex].player);
        valid = 1;
        if (tributeFilter == (tributeCount == 0)) {
            continue;
        }
        for (chosen = 0; chosen < tributeCount; chosen++) {
            packed = func_ov020_02246904(player, id, 0, chosen, tributes);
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
        func_ov020_0224922c(player);
        slot = func_ov020_02249168(player, id, 0, tributeCount, tributes);
        if (slot >= 0) {
            Ov020_ComputeCardStats(player, slot, stats);
        }
        damage = func_ov020_02248ff0(player);
        data_ov020_0227f858.unk1c = Ov020_CountMonsters(player);
        data_ov020_0227f858.unk20 = Ov020_CountMonsters(1 - player);
        func_ov020_02249314(backup, player);
        if (slot >= 0 && stats[4] >= 900 && data_ov020_0227f858.unk24[slot] != 0) {
            if (bestDamage < damage) {
                better = 1;
            }
            if (damage == bestDamage && bestLosses < data_ov020_0227f858.unk18) {
                if (data_ov020_0227f858.unk1c != 0) {
                    better = 1;
                }
            }
            if (better) {
                bestDamage = damage;
                bestLosses = data_ov020_0227f858.unk18;
                bestIndex = handIndex;
            }
        }
    } while (++handIndex < gOv020_Duel.players[player & 1].handCount);
    return bestIndex;
}
