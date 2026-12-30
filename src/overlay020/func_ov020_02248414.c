typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];

extern int Ov020_AiFindPreferredTribute(int player, int forSummon);
extern void func_ov020_022452a8(int player, int *attack, int *defence, int faceUpOnly);
extern int Card_IsMonster(int id);
extern int func_ov020_02246d1c(int player, int flag, u16 id);
extern int func_ov020_0223cbec(int player, int copy);
extern int func_ov020_022467ac(int player, int copy);
extern int func_ov020_02246904(int player, int id, int mode, int chosen, u16 *tributes);
extern int func_ov020_022475bc(int player, int cardId, int faceUp, int arg3);
extern void func_ov020_02248bb8(int player, int id, int tributeCount, u16 *tributes, int *stats);
extern int func_ov020_02247f4c(int player, int attack, int defense);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021ca054(int player);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021c5f0c(int player, u32 cardId);
extern int func_ov020_021c2f5c(int player, int a);
extern int Ov020_CountSpellsAndTraps(int a);
extern int func_ov020_021c2fe0(int player);
extern int Ov020_AiCompareBoards(int player);
extern int func_ov020_0224d9cc(int player);
extern int func_ov020_021c6078(int player, int copy);

int func_ov020_02248414(int player, int *setMonster) {
    u32 i;
    int otherAttack;
    int ownAttack;
    int ownDefence;
    u16 tributes[3];
    int stats[6];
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
    func_ov020_022452a8(1 - player, &otherAttack, (int *)&i, 1);
    func_ov020_022452a8(player, &ownAttack, &ownDefence, 0);
    ownBest = ownAttack > ownDefence ? ownAttack : ownDefence;
    i = 0;
    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            id = data_ov020_0228104c[player & 1].hand[i].id;
            if (Card_IsMonster(id) == 0) {
                continue;
            }
            if (func_ov020_02246d1c(player, 2, id) != 0) {
                continue;
            }
            summonMask = func_ov020_0223cbec(player, data_ov020_0228104c[player & 1].hand[i].player +
                data_ov020_0228104c[player & 1].hand[i].index * 2);
            if (summonMask == 0) {
                continue;
            }
            tributeCount = func_ov020_022467ac(player, data_ov020_0228104c[player & 1].hand[i].player +
                data_ov020_0228104c[player & 1].hand[i].index * 2);
            canPay = 1;
            for (chosen = 0; chosen < tributeCount; chosen++) {
                tribute = func_ov020_02246904(player, id, 0, chosen, tributes);
                if (tribute < 0) {
                    canPay = 0;
                    break;
                }
                tributes[chosen] = tribute;
            }
            if (canPay == 0) {
                continue;
            }
            position = func_ov020_022475bc(player, id, 0, 0);
            func_ov020_02248bb8(player, id, tributeCount, tributes, stats);
            if (position == -1) {
                position = func_ov020_02247f4c(player, stats[4], stats[5]);
                if (position == -1) {
                    position = stats[4] <= stats[5];
                }
            }
            position = position == 0;
            if (summonMask == 0x10 && position == 0) {
                continue;
            }
            if (summonMask == 0x40 && position != 0) {
                continue;
            }
            power = stats[4] > stats[5] ? stats[4] : stats[5];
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
        } while (++i < data_ov020_0228104c[player & 1].unkC);
    }
    if (selected > -1) {
        return selected;
    }
    *setMonster = 1;
    if (hasPreferredTribute == 0 && Ov020_CountFreeMonsterZones(player) != 0 && func_ov020_021ca054(player) != 0) {
        if (Ov020_CountMonsters(1 - player) > 0) {
            found = func_ov020_021c5f0c(player, 0x179a);
            if (found > -1) {
                return found;
            }
            found = func_ov020_021c5f0c(player, 0x119b);
            if (found > -1) {
                return found;
            }
            found = func_ov020_021c5f0c(player, 0x11c3);
            if (found > -1) {
                return found;
            }
        }
        if (func_ov020_021c2f5c(player, 0x16) > 0) {
            found = func_ov020_021c5f0c(player, 0x1152);
            if (found > -1) {
                return found;
            }
        }
        if (func_ov020_021c2f5c(player, 0x17) > 0) {
            found = func_ov020_021c5f0c(player, 0x100c);
            if (found > -1) {
                return found;
            }
        }
        if (data_ov020_02281058[player & 1].unk0 < 3 ||
            data_ov020_02281058[(1 - player) & 1].unk0 > data_ov020_02281058[player & 1].unk0 + 2) {
            found = func_ov020_021c5f0c(player, 0x11c2);
            if (found > -1) {
                return found;
            }
            found = func_ov020_021c5f0c(player, 0x11f5);
            if (found > -1) {
                return found;
            }
        }
        if (Ov020_CountSpellsAndTraps(1 - player) > 1) {
            found = func_ov020_021c5f0c(player, 0x10b0);
            if (found > -1) {
                return found;
            }
        }
        if (func_ov020_021c2fe0(1 - player) > 1) {
            found = func_ov020_021c5f0c(player, 0x11f0);
            if (found > -1) {
                return found;
            }
        }
        if (func_ov020_021c2fe0(1 - player) > 0) {
            found = func_ov020_021c5f0c(player, 0x1086);
            if (found > -1) {
                return found;
            }
        }
        if (Ov020_AiCompareBoards(player) < 0) {
            found = func_ov020_021c5f0c(player, 0x1369);
            if (found > -1) {
                return found;
            }
            found = func_ov020_021c5f0c(player, 0x1331);
            if (found > -1) {
                return found;
            }
        }
    }
    if (Ov020_CountFreeMonsterZones(player) != 0) {
        u32 card;
        int priority = func_ov020_0224d9cc(player) != 0 ? 1 : 2;
        i = 0;
        if (i < data_ov020_02281058[player & 1].unk0) {
            do {
                card = data_ov020_0228104c[player & 1].hand[i].id;
                if (Card_IsMonster(card) == 0) {
                    continue;
                }
                if (func_ov020_021c6078(player, data_ov020_0228104c[player & 1].hand[i].player +
                        data_ov020_0228104c[player & 1].hand[i].index * 2) > 4) {
                    continue;
                }
                if (func_ov020_02246d1c(player, priority, card) != 0) {
                    continue;
                }
                summonMask = func_ov020_0223cbec(player, data_ov020_0228104c[player & 1].hand[i].player +
                    data_ov020_0228104c[player & 1].hand[i].index * 2);
                if (summonMask == 0) {
                    continue;
                }
                if (summonMask & 0x40) {
                    *setMonster = 1;
                } else {
                    *setMonster = 0;
                }
                return i;
            } while (++i < data_ov020_0228104c[player & 1].unkC);
        }
    }
    return -1;
}
