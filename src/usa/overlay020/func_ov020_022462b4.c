#include "../game/ov020_core.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_AiFindPreferredTribute(int player, int forSummon);
extern void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);
extern int Card_IsMonster(int id);
extern int func_ov020_02244bbc(int player, int level, int cardId);
extern int func_ov020_0223aa8c(int player, int copy);
extern int func_ov020_0224464c(int player, int copy);
extern int func_ov020_022447a4(int player, int id, int mode, int chosen, u16 *tributes);
extern int func_ov020_0224545c(int player, int cardId, int faceUp, int arg3);
extern void func_ov020_02246a58(int player, int id, int tributeCount, u16 *tributes, Ov020CardStats *stats);
extern int func_ov020_02245dec(int player, int attack, int defense);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c7f98(int player);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021c3e50(int player, u32 cardId);
extern int Ov020_CountInGraveByType(int player, int a);
extern int Ov020_CountSpellsAndTraps(int a);
extern int Ov020_CountSetSpellTraps(int player);
extern int Ov020_AiCompareBoards(int player);
extern int func_ov020_0224b86c(int player);
extern int func_ov020_021c3fbc(int player, int copy);

int func_ov020_022462b4(int player, int *setMonster) {
    u32 i;
    int otherAttack;
    int ownAttack;
    int ownDefence;
    u16 tributes[3];
    Ov020CardStats stats;
    int ownBest;
    int hasPreferredTribute;
    int selected = -1;
    int summonMask;
    int canPay;
    int id;
    int tributeCount;
    int chosen;
    int tribute;
    int power;
    int position;
    int found;

    hasPreferredTribute = Ov020_AiFindPreferredTribute(player, 1) != -1;
    /* The hand index also receives the unused defence result. */
    Ov020_AiGetHighestAttackAndDefense(1 - player, &otherAttack, (int *)&i, 1);
    Ov020_AiGetHighestAttackAndDefense(player, &ownAttack, &ownDefence, 0);
    ownBest = ownAttack > ownDefence ? ownAttack : ownDefence;
    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            id = gOv020_Duel.players[player & 1].hand[i].id;
            if (Card_IsMonster(id) == 0) {
                continue;
            }
            if (func_ov020_02244bbc(player, 2, (u16)id) != 0) {
                continue;
            }
            summonMask = func_ov020_0223aa8c(player, gOv020_Duel.players[player & 1].hand[i].player +
                gOv020_Duel.players[player & 1].hand[i].index * 2);
            if (summonMask == 0) {
                continue;
            }
            tributeCount = func_ov020_0224464c(player, gOv020_Duel.players[player & 1].hand[i].player +
                gOv020_Duel.players[player & 1].hand[i].index * 2);
            canPay = 1;
            for (chosen = 0; chosen < tributeCount; chosen++) {
                tribute = func_ov020_022447a4(player, id, 0, chosen, tributes);
                if (tribute < 0) {
                    canPay = 0;
                    break;
                }
                tributes[chosen] = tribute;
            }
            if (canPay == 0) {
                continue;
            }
            position = func_ov020_0224545c(player, id, 0, 0);
            func_ov020_02246a58(player, id, tributeCount, tributes, &stats);
            if (position == -1) {
                position = func_ov020_02245dec(player, stats.attack, stats.defense);
                if (position == -1) {
                    position = stats.attack <= stats.defense;
                }
            }
            position = position == 0;
            if (summonMask == 0x10 && position == 0) {
                continue;
            }
            if (summonMask == 0x40 && position != 0) {
                continue;
            }
            power = stats.attack > stats.defense ? stats.attack : stats.defense;
            if (hasPreferredTribute != 0 && tributeCount != 0) {
                selected = i;
                *setMonster = position == 0;
            }
            if (power > otherAttack) {
                selected = i;
                *setMonster = position == 0;
            }
            if (power > ownBest) {
                selected = i;
                *setMonster = position == 0;
            }
            if (tributeCount == 0) {
                selected = i;
                *setMonster = position == 0;
            }
        } while (++i < gOv020_Duel.players[player & 1].handCount);
    }
    if (selected > -1) {
        return selected;
    }
    *setMonster = 1;
    if (hasPreferredTribute == 0 && Ov020_CountFreeMonsterZones(player) != 0 && func_ov020_021c7f98(player) != 0) {
        if (Ov020_CountMonsters(1 - player) > 0) {
            found = func_ov020_021c3e50(player, 0x179a);
            if (found > -1) {
                return found;
            }
            found = func_ov020_021c3e50(player, 0x119b);
            if (found > -1) {
                return found;
            }
            found = func_ov020_021c3e50(player, 0x11c3);
            if (found > -1) {
                return found;
            }
        }
        if (Ov020_CountInGraveByType(player, 0x16) > 0) {
            found = func_ov020_021c3e50(player, 0x1152);
            if (found > -1) {
                return found;
            }
        }
        if (Ov020_CountInGraveByType(player, 0x17) > 0) {
            found = func_ov020_021c3e50(player, 0x100c);
            if (found > -1) {
                return found;
            }
        }
        if (gOv020_HandCounts[player & 1].value < 3 ||
            gOv020_HandCounts[(1 - player) & 1].value > gOv020_HandCounts[player & 1].value + 2) {
            found = func_ov020_021c3e50(player, 0x11c2);
            if (found > -1) {
                return found;
            }
            found = func_ov020_021c3e50(player, 0x11f5);
            if (found > -1) {
                return found;
            }
        }
        if (Ov020_CountSpellsAndTraps(1 - player) > 1) {
            found = func_ov020_021c3e50(player, 0x10b0);
            if (found > -1) {
                return found;
            }
        }
        if (Ov020_CountSetSpellTraps(1 - player) > 1) {
            found = func_ov020_021c3e50(player, 0x11f0);
            if (found > -1) {
                return found;
            }
        }
        if (Ov020_CountSetSpellTraps(1 - player) > 0) {
            found = func_ov020_021c3e50(player, 0x1086);
            if (found > -1) {
                return found;
            }
        }
        if (Ov020_AiCompareBoards(player) < 0) {
            found = func_ov020_021c3e50(player, 0x1369);
            if (found > -1) {
                return found;
            }
            found = func_ov020_021c3e50(player, 0x1331);
            if (found > -1) {
                return found;
            }
        }
    }
    if (Ov020_CountFreeMonsterZones(player) != 0) {
        u32 card;
        int priority = func_ov020_0224b86c(player) != 0 ? 1 : 2;
        i = 0;
        if (i < gOv020_HandCounts[player & 1].value) {
            do {
                card = gOv020_Duel.players[player & 1].hand[i].id;
                if (Card_IsMonster(card) == 0) {
                    continue;
                }
                if (func_ov020_021c3fbc(player, gOv020_Duel.players[player & 1].hand[i].player +
                        gOv020_Duel.players[player & 1].hand[i].index * 2) > 4) {
                    continue;
                }
                if (func_ov020_02244bbc(player, priority, (u16)card) != 0) {
                    continue;
                }
                summonMask = func_ov020_0223aa8c(player, gOv020_Duel.players[player & 1].hand[i].player +
                    gOv020_Duel.players[player & 1].hand[i].index * 2);
                if (summonMask == 0) {
                    continue;
                }
                if (summonMask & 0x40) {
                    *setMonster = 1;
                } else {
                    *setMonster = 0;
                }
                return i;
            } while (++i < gOv020_Duel.players[player & 1].handCount);
        }
    }
    return -1;
}
