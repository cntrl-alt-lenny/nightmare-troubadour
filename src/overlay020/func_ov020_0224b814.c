typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 cardId;
    u16 player : 1;
    u16 unk2_1 : 5;
    u16 unk2_6 : 6;
    u16 unk2_c : 4;
} Ov020Effect;

typedef struct {
    int unk0;
    int unk4;
    u8 pad8[0x14];
    int unk1c;
    int unk20;
} Ov020Battle;

typedef struct {
    u32 id : 13;
    u32 unk0_d : 19;
    int unk4;
    int unk8;
    int unkc;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern Ov020Battle gOv020_Battle;
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_GetSlotAttack(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);
extern u32 Card_GetLevel(int id);
extern int func_0202af8c(int card);
extern int func_0202b314(int id);
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);
extern int func_ov020_0224d9cc(int player);
extern int Card_IsRitualMonster(int id);
extern int Ov020_AiRateLifeGain(int player);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern int func_ov020_021c6c60(int player, int slot);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021c5e0c(int player);

int func_ov020_0224b814(Ov020Effect *effect, Ov020Effect *previous) {
    int defender;
    int direct;
    int defense;
    int player;
    int attackerSlot;
    int targetSlot;
    int attack;
    int attacker;
    int i;
    int id;

    if (effect->unk2_6 == 0x12 || effect->unk2_6 == 0x13) {
        player = effect->player;
        attacker = gOv020_Battle.unk0;
        attackerSlot = gOv020_Battle.unk1c;
        defender = gOv020_Battle.unk4;
        targetSlot = gOv020_Battle.unk20;
        direct = targetSlot >= 5;
        attack = Ov020_GetSlotAttack(attacker, attackerSlot);
        defense = direct ? 0
                  : func_ov020_021ca8b8(defender, targetSlot)->unk8 != 0
                      ? func_ov020_021c6fc0(defender, targetSlot)
                      : Ov020_GetSlotAttack(defender, targetSlot);

        switch (effect->cardId) {
        case 0x1254:
        case 0x12e2:
        case 0x1402:
        case 0x14f5:
        case 0x153f:
        case 0x16a7:
        case 0x16e2:
            return attacker == 1 - effect->player;
        case 0x171a:
            if (attacker == 1 - effect->player) {
                id = func_ov020_021ca8b8(attacker, attackerSlot)->id;
                if ((int)Card_GetLevel(id) > 4 || func_0202af8c(id) != 0) {
                    return 1;
                }
                if (direct && attack >= data_ov020_0228104c[player & 1].unk0) {
                    return 1;
                }
            }
            return 0;
        case 0x140a:
            if (attacker == 1 - player && !direct && attack >= defense) {
                for (i = 0; i < 5; i++) {
                    if (i != targetSlot && func_ov020_021ca8b8(player, i)->id != 0 &&
                        func_ov020_021ca8b8(player, i)->unk8 == 0 &&
                        Ov020_GetSlotAttack(player, i) > attack) {
                        return 1;
                    }
                }
            }
            return 0;
        case 0x1420:
            if (attacker == 1 - player && !direct && attack >= defense) {
                if (attack >= data_ov020_0228104c[player & 1].unk0) {
                    return 0;
                }
                if (func_ov020_021ca8b8(defender, targetSlot)->unkc == 0) {
                    return 0;
                }
                return func_0202b314(func_ov020_021ca8b8(defender, targetSlot)->id) != 0;
            }
            return 0;
        case 0x146b:
            if (attacker == 1 - player && !direct && attack >= defense) {
                for (i = 0; i < 5; i++) {
                    if (i != attackerSlot && func_ov020_021ca8b8(1 - player, i)->id != 0 &&
                        func_ov020_021ca8b8(1 - player, i)->unkc != 0 &&
                        Ov020_GetSlotAttack(1 - player, i) < defense) {
                        return 1;
                    }
                }
            }
            return 0;
        case 0x1316:
        case 0x1317:
        case 0x1381:
        case 0x13f9:
        case 0x1805:
            if (attacker == 1 - player) {
                if (!direct) {
                    if (attack >= defense) {
                        return 1;
                    }
                } else {
                    if (attack >= data_ov020_0228104c[player & 1].unk0) {
                        return 1;
                    }
                    if (attack >= 1500) {
                        return 1;
                    }
                    /* the original ignores the count */
                    Ov020_CountMonstersWithFilters(1 - player, 1, 1);
                    return 1;
                }
                if (func_ov020_0224d9cc(player) != 0) {
                    return 1;
                }
            }
            return 0;
        case 0x13fe:
            if (attacker == 1 - player &&
                Card_IsRitualMonster(func_ov020_021ca8b8(attacker, attackerSlot)->id) != 0) {
                return 1;
            }
            return 0;
        case 0x12c4:
            if (attacker == 1 - player) {
                if (direct) {
                    return 1;
                }
                if (attack >= defense) {
                    return 1;
                }
                if (previous != 0 && previous->player == 1 - player) {
                    return 1;
                }
            }
            return 0;
        case 0x1404:
            if (attacker == 1 - player) {
                if (attack >= data_ov020_0228104c[(1 - player) & 1].unk0) {
                    return 1;
                }
                if (attack >= 1500) {
                    return 1;
                }
                if (direct) {
                    if (attack >= data_ov020_0228104c[player & 1].unk0) {
                        return 1;
                    }
                } else if (attack >= defense) {
                    return 1;
                }
            }
            return 0;
        case 0x1380:
            if (Ov020_AiRateLifeGain(player) == 0) {
                return 0;
            }
            /* fall through */
        case 0x1103:
        case 0x1243:
        case 0x14b2:
            if (attacker == 1 - player) {
                if (direct && attack >= data_ov020_0228104c[player & 1].unk0) {
                    return 1;
                }
                for (i = 0; i < 5; i++) {
                    if (i != attackerSlot && func_ov020_021c2248(1 - player, i, 1) != 0 &&
                        attack < Ov020_GetSlotAttack(1 - player, i)) {
                        return 0;
                    }
                }
                return 1;
            }
            return 0;
        case 0x140e:
            if (attacker == 1 - player) {
                return func_ov020_021c6c60(attacker, attackerSlot) >= 4;
            }
            return 0;
        case 0x1538:
            if (attacker == 1 - player && direct &&
                attack >= data_ov020_0228104c[player & 1].unk0) {
                return 1;
            }
            return 0;
        case 0x12d2:
        case 0x137d:
        case 0x17b7:
            if (attacker == 1 - player && direct && Ov020_CountMonsters(effect->player) == 0) {
                return 1;
            }
            return 0;
        case 0x1362:
            if (attacker == 1 - player && !direct) {
                if (func_0202b314(func_ov020_021ca8b8(defender, targetSlot)->id) != 0) {
                    return func_ov020_021ca8b8(defender, targetSlot)->unkc;
                }
                if (attack >= defense && defense >= 1800) {
                    return 1;
                }
            }
            return 0;
        case 0x1231:
            if (attacker == 1 - player && !direct && attack >= defense &&
                Ov020_CountMonstersWithFilters(player, 1, 0) != 0) {
                return 1;
            }
            return 0;
        case 0x1561:
            if (attacker == 1 - player && !direct) {
                if (data_ov020_0228104c[effect->player & 1].unk0 <= attack) {
                    return 0;
                }
                if (attack <= defense) {
                    return 0;
                }
                return func_ov020_021c5e0c(effect->player) != 0;
            }
            return 0;
        }
    }
    return 0;
}
