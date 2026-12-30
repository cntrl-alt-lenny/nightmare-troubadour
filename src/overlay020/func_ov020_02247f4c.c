typedef struct {
    int unk0;
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_02248140(int player, int skipSlot);
extern int func_ov020_022451dc(int player, int target, int arg2, int arg3, int arg4);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_02244db8(int player, int target);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);

int func_ov020_02247f4c(int player, int attack, int defense) {
    int shortfall;
    int ownBest;
    int opposingAttack;
    int ownDefence;
    int opponent;

    opponent = 1 - player;
    opposingAttack = func_ov020_02248140(opponent, -1);
    ownBest = func_ov020_022451dc(player, player, -1, 1, 0);
    ownDefence = func_ov020_022451dc(player, player, -1, 0, 1);

    if (Ov020_CountMonsters(opponent) == 0 &&
            data_ov020_0228104c[opponent & 1].unk0 <= func_ov020_02244db8(player, player)) {
        if (attack != 0) {
            return 0;
        }
    }
    if (attack == 0) {
        return 1;
    }
    if (func_ov020_021c45c8(player, 0x13f9) != 0) {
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
        if (shortfall <= 300 && data_ov020_0228104c[player & 1].unk0 > 300) {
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
