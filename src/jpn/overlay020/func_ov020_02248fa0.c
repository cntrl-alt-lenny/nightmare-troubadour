#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);
extern int Ov020_CountMonstersInGrave(int player);
extern int Card_GetAttack(int id);
extern int Ov020_CountFaceUpMonstersOfType(int player, int type);
extern int func_ov020_021c0048(int player, int slot, int mode);

#define AT_LEAST_ZERO(x) ((x) < 0 ? 0 : (x))

int func_ov020_02248fa0(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->event == 0x14) {
        int side = effect->player;
        int slot;
        int other;
        int otherSlot;
        int player;
        int direct;
        int attackChange;
        int defenceChange;

        player = gOv020_Battle.player;
        slot = gOv020_Battle.slot;
        other = gOv020_Battle.other;
        otherSlot = gOv020_Battle.otherSlot;
        direct = otherSlot >= 5;

        /* the results of these calls are not used */
        Ov020_GetSlotAttack(player, slot);
        if (!direct) {
            if (Ov020_GetSlot(other, otherSlot)->battlePosition != 0) {
                Ov020_GetSlotDefense(other, otherSlot);
            } else {
                Ov020_GetSlotAttack(other, otherSlot);
            }
        }

        defenceChange = attackChange = 0;
        switch (effect->id) {
        case 0x12cf:
            defenceChange = attackChange = 400;
            break;
        case 0x12d0:
            defenceChange = attackChange = -400;
            break;
        case 0x12f1:
            attackChange = 500;
            break;
        case 0x12f2:
            defenceChange = 500;
            break;
        case 0x1329:
            attackChange = 700;
            break;
        case 0x132a:
            defenceChange = 700;
            break;
        case 0x1330:
            defenceChange = -500;
            break;
        case 0x13ee:
            attackChange = -700;
            break;
        case 0x1492:
            attackChange = Ov020_CountMonstersInGrave(side) * 100;
            break;
        case 0x14eb:
            attackChange = -Card_GetAttack(Ov020_GetSlot(other, otherSlot)->card.id) / 2;
            break;
        case 0x14be:
            attackChange = -gOv020_Duel.players[effect->player & 1].lifePoints;
            break;
        case 0x1882:
            attackChange = Ov020_CountFaceUpMonstersOfType(side, 11) * 200;
            break;
        }

        if (direct) {
            int i;
            int count = 0;

            for (i = 0; i <= 4; i++) {
                count += func_ov020_021c0048(player, i, 1);
            }
            if (count > 1) {
                switch (effect->id) {
                case 0x12cf:
                    return effect->player == player;
                case 0x12d0:
                    return effect->player == other;
                }
            }
        } else if (player != other && (attackChange | defenceChange) != 0) {
            if (side == other) {
                int defending = Ov020_GetSlot(side, otherSlot)->battlePosition;
                int attack = Ov020_GetSlotAttack(1 - side, slot);
                int value;
                int change;

                if (defending) {
                    value = Ov020_GetSlotDefense(side, otherSlot);
                } else {
                    value = Ov020_GetSlotAttack(side, otherSlot);
                }
                if (defending) {
                    change = AT_LEAST_ZERO(-attackChange) + AT_LEAST_ZERO(defenceChange);
                } else {
                    change = AT_LEAST_ZERO(-attackChange) + AT_LEAST_ZERO(attackChange);
                }
                if (attack > value && attack <= value + change) {
                    return 1;
                }
            } else {
                int defending = Ov020_GetSlot(1 - side, otherSlot)->battlePosition;
                int attack = Ov020_GetSlotAttack(side, slot);
                int value;
                int change;

                if (defending) {
                    value = Ov020_GetSlotDefense(1 - side, otherSlot);
                } else {
                    value = Ov020_GetSlotAttack(1 - side, otherSlot);
                }
                if (defending) {
                    change = AT_LEAST_ZERO(attackChange) + AT_LEAST_ZERO(-defenceChange);
                } else {
                    change = AT_LEAST_ZERO(attackChange) + AT_LEAST_ZERO(-attackChange);
                }
                if (attack <= value && attack + change > value) {
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
