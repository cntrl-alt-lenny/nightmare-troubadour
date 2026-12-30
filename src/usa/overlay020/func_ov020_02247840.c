#include "../game/ov020_duel.h"

extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);
extern int func_ov020_021c06ec(int player, int slot);
extern int func_ov020_02245fe0(int player, int skipSlot);

int func_ov020_02247840(int player, int attacker, int target, int checkCost) {
    int direct = target > 4;
    int opponent = 1 - player;

    switch (Ov020_GetSlot(player, attacker)->card.id) {
    case 0x1115:
        if (Ov020_CanAttackDirectlyWithoutBlockers(player, attacker) == 0 ||
            Ov020_GetSlotAttack(player, attacker) < gOv020_Duel.players[opponent & 1].lifePoints) {
            if (checkCost != 0 && gOv020_Duel.players[player & 1].lifePoints > 4000) {
                return 0;
            }
        }
        break;
    case 0x128f:
    case 0x12a0:
        if (checkCost != 0) {
            int i;
            int attack = Ov020_GetSlotAttack(player, attacker);
            int hasWeaker = 0;

            for (i = 0; i < 5; i++) {
                if (Ov020_GetSlot(player, i)->card.id != 0) {
                    if (Ov020_GetSlotAttack(player, i) < attack) {
                        hasWeaker = 1;
                    }
                }
            }
            if (hasWeaker == 0) {
                return 0;
            }
        }
        break;
    case 0x1419:
        if (!direct) {
            if (Ov020_GetSlot(opponent, target)->faceUp == 0) {
                return 0;
            }
            if (Ov020_GetSlot(opponent, target)->battlePosition != 0) {
                if (Ov020_GetSlotDefense(opponent, target) < 2000) {
                    return 0;
                }
            } else {
                int otherAttack = Ov020_GetSlotAttack(opponent, target);

                if (otherAttack > 1000 && otherAttack < 1900) {
                    return 0;
                }
            }
        }
        break;
    case 0x13a7:
        if (Ov020_GetSlot(opponent, target)->battlePosition != 0) {
            return 0;
        }
        if (gOv020_Duel.players[player & 1].lifePoints <= 2000) {
            return 0;
        }
        break;
    case 0x16bf:
        return 1;
    }

    if (!direct) {
        if (Ov020_GetSlot(opponent, target)->card.id == 0x148a &&
            Ov020_GetSlot(opponent, target)->faceUp != 0) {
            int i;

            for (i = 0; i <= 4; i++) {
                int id = Ov020_GetSlot(opponent, i)->card.id;

                if (id != 0) {
                    if (Ov020_GetSlot(opponent, i)->faceUp == 0 || id != 0x148a) {
                        return 0;
                    }
                }
            }
        }
        if (func_ov020_021c06ec(player, attacker) != 0) {
            if (Ov020_GetSlotAttack(player, attacker) + 1000 <=
                func_ov020_02245fe0(opponent, target)) {
                return 0;
            }
        }
    } else {
        if (Ov020_GetSlotAttack(player, attacker) >= gOv020_Duel.players[opponent & 1].lifePoints) {
            return 1;
        }
        if (func_ov020_021c06ec(player, attacker) != 0) {
            if (Ov020_GetSlotAttack(player, attacker) < 300 ||
                Ov020_GetSlotAttack(player, attacker) + 1000 <=
                    func_ov020_02245fe0(opponent, -1)) {
                return 0;
            }
        }
    }
    return 1;
}
