#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);
extern u32 Card_GetLevel(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_GetFlipKind(int id);
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);
extern int func_ov020_0224b5e4(int player);
extern int Card_IsFusion(int id);
extern int Ov020_AiRateLifeGain(int player);
extern int func_ov020_021c0048(int player, int slot, int mode);
extern int func_ov020_021c4a60(int player, int slot);
extern int func_ov020_021c1c68(int player);
extern int func_ov020_021c3c0c(int player);

int func_ov020_0224942c(Ov020Effect *effect, Ov020Effect *previous) {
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

    if (effect->event == 0x12 || effect->event == 0x13) {
        player = effect->player;
        attacker = gOv020_Battle.player;
        attackerSlot = gOv020_Battle.slot;
        defender = gOv020_Battle.other;
        targetSlot = gOv020_Battle.otherSlot;
        direct = targetSlot >= 5;
        attack = Ov020_GetSlotAttack(attacker, attackerSlot);
        defense = direct ? 0
                  : Ov020_GetSlot(defender, targetSlot)->battlePosition != 0
                      ? Ov020_GetSlotDefense(defender, targetSlot)
                      : Ov020_GetSlotAttack(defender, targetSlot);

        switch (effect->id) {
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
                id = Ov020_GetSlot(attacker, attackerSlot)->card.id;
                if ((int)Card_GetLevel(id) > 4 || Card_IsSpecialSummonOnly(id) != 0) {
                    return 1;
                }
                if (direct && attack >= gOv020_Duel.players[player & 1].lifePoints) {
                    return 1;
                }
            }
            return 0;
        case 0x140a:
            if (attacker == 1 - player && !direct && attack >= defense) {
                for (i = 0; i < 5; i++) {
                    if (i != targetSlot && Ov020_GetSlot(player, i)->card.id != 0 &&
                        Ov020_GetSlot(player, i)->battlePosition == 0 &&
                        Ov020_GetSlotAttack(player, i) > attack) {
                        return 1;
                    }
                }
            }
            return 0;
        case 0x1420:
            if (attacker == 1 - player && !direct && attack >= defense) {
                if (attack >= gOv020_Duel.players[player & 1].lifePoints) {
                    return 0;
                }
                if (Ov020_GetSlot(defender, targetSlot)->faceUp == 0) {
                    return 0;
                }
                return Card_GetFlipKind(Ov020_GetSlot(defender, targetSlot)->card.id) != 0;
            }
            return 0;
        case 0x146b:
            if (attacker == 1 - player && !direct && attack >= defense) {
                for (i = 0; i < 5; i++) {
                    if (i != attackerSlot && Ov020_GetSlot(1 - player, i)->card.id != 0 &&
                        Ov020_GetSlot(1 - player, i)->faceUp != 0 &&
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
                    if (attack >= gOv020_Duel.players[player & 1].lifePoints) {
                        return 1;
                    }
                    if (attack >= 1500) {
                        return 1;
                    }
                    /* the original ignores the count */
                    Ov020_CountMonstersWithFilters(1 - player, 1, 1);
                    return 1;
                }
                if (func_ov020_0224b5e4(player) != 0) {
                    return 1;
                }
            }
            return 0;
        case 0x13fe:
            if (attacker == 1 - player &&
                Card_IsFusion(Ov020_GetSlot(attacker, attackerSlot)->card.id) != 0) {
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
                if (attack >= gOv020_Duel.players[(1 - player) & 1].lifePoints) {
                    return 1;
                }
                if (attack >= 1500) {
                    return 1;
                }
                if (direct) {
                    if (attack >= gOv020_Duel.players[player & 1].lifePoints) {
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
                if (direct && attack >= gOv020_Duel.players[player & 1].lifePoints) {
                    return 1;
                }
                for (i = 0; i < 5; i++) {
                    if (i != attackerSlot && func_ov020_021c0048(1 - player, i, 1) != 0 &&
                        attack < Ov020_GetSlotAttack(1 - player, i)) {
                        return 0;
                    }
                }
                return 1;
            }
            return 0;
        case 0x140e:
            if (attacker == 1 - player) {
                return func_ov020_021c4a60(attacker, attackerSlot) >= 4;
            }
            return 0;
        case 0x1538:
            if (attacker == 1 - player && direct &&
                attack >= gOv020_Duel.players[player & 1].lifePoints) {
                return 1;
            }
            return 0;
        case 0x12d2:
        case 0x137d:
        case 0x17b7:
            if (attacker == 1 - player && direct && func_ov020_021c1c68(effect->player) == 0) {
                return 1;
            }
            return 0;
        case 0x1362:
            if (attacker == 1 - player && !direct) {
                if (Card_GetFlipKind(Ov020_GetSlot(defender, targetSlot)->card.id) != 0) {
                    return Ov020_GetSlot(defender, targetSlot)->faceUp;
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
                if (gOv020_Duel.players[effect->player & 1].lifePoints <= attack) {
                    return 0;
                }
                if (attack <= defense) {
                    return 0;
                }
                return func_ov020_021c3c0c(effect->player) != 0;
            }
            return 0;
        }
    }
    return 0;
}
