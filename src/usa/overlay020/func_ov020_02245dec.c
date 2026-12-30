#include "../game/ov020_duel.h"

extern int func_ov020_02245fe0(int player, int skipSlot);
extern int func_ov020_0224307c(int player, int target, int arg2, int arg3, int arg4);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_02242c58(int player, int target);
extern int func_ov020_021c250c(int player, int cardId);
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);

int func_ov020_02245dec(int player, int attack, int defense) {
    int shortfall;
    int ownBest;
    int opposingAttack;
    int ownDefence;
    int opponent;

    opponent = 1 - player;
    opposingAttack = func_ov020_02245fe0(opponent, -1);
    ownBest = func_ov020_0224307c(player, player, -1, 1, 0);
    ownDefence = func_ov020_0224307c(player, player, -1, 0, 1);

    if (Ov020_CountMonsters(opponent) == 0 &&
            gOv020_Duel.players[opponent & 1].lifePoints <= func_ov020_02242c58(player, player)) {
        if (attack != 0) {
            return 0;
        }
    }
    if (attack == 0) {
        return 1;
    }
    if (func_ov020_021c250c(player, 0x13f9) != 0) {
        return 0;
    }
    shortfall = opposingAttack - attack;
    if (shortfall >= 1000) {
        return 1;
    }
    if (attack >= defense) {
        if (attack >= opposingAttack) {
            return 0;
        }
        if (shortfall <= 300 && gOv020_Duel.players[player & 1].lifePoints > 300) {
            return 0;
        }
    } else {
        if (attack >= opposingAttack && attack >= 1700) {
            return 0;
        }
        if (ownBest <= ownDefence) {
            ownBest = ownDefence;
        }
        if (defense >= ownBest && defense > 1500) {
            return 1;
        }
        if (Ov020_CountMonstersWithFilters(opponent, 1, 0) != 0) {
            if (attack >= opposingAttack) {
                return 0;
            }
        }
    }
    if (attack + 300 < opposingAttack) {
        return 1;
    }
    return -1;
}
