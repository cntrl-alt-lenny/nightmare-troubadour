typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);
extern int func_ov020_021c27a8(int player, int slot);
extern int func_ov020_02248140(int player, int skipSlot);

int func_ov020_022499a0(int player, int attacker, int target, int checkCost) {
    int direct = target > 4;
    int opponent = 1 - player;

    switch (func_ov020_021ca8b8(player, attacker)->unk0) {
    case 0x1115:
        if (Ov020_CanAttackDirectlyWithoutBlockers(player, attacker) == 0 ||
            Ov020_GetSlotAttack(player, attacker) < data_ov020_0228104c[opponent & 1].unk0) {
            if (checkCost != 0 && data_ov020_0228104c[player & 1].unk0 > 4000) {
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
                if (func_ov020_021ca8b8(player, i)->unk0 != 0) {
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
            if (func_ov020_021ca8b8(opponent, target)->unkC == 0) {
                return 0;
            }
            if (func_ov020_021ca8b8(opponent, target)->unk8 != 0) {
                if (func_ov020_021c6fc0(opponent, target) < 2000) {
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
        if (func_ov020_021ca8b8(opponent, target)->unk8 != 0) {
            return 0;
        }
        if (data_ov020_0228104c[player & 1].unk0 <= 2000) {
            return 0;
        }
        break;
    case 0x16bf:
        return 1;
    }

    if (!direct) {
        if (func_ov020_021ca8b8(opponent, target)->unk0 == 0x148a &&
            func_ov020_021ca8b8(opponent, target)->unkC != 0) {
            int i;

            for (i = 0; i <= 4; i++) {
                int id = func_ov020_021ca8b8(opponent, i)->unk0;

                if (id != 0) {
                    if (func_ov020_021ca8b8(opponent, i)->unkC == 0 || id != 0x148a) {
                        return 0;
                    }
                }
            }
        }
        if (func_ov020_021c27a8(player, attacker) != 0) {
            if (Ov020_GetSlotAttack(player, attacker) + 1000 <=
                func_ov020_02248140(opponent, target)) {
                return 0;
            }
        }
    } else {
        if (Ov020_GetSlotAttack(player, attacker) >= data_ov020_0228104c[opponent & 1].unk0) {
            return 1;
        }
        if (func_ov020_021c27a8(player, attacker) != 0) {
            if (Ov020_GetSlotAttack(player, attacker) < 300 ||
                Ov020_GetSlotAttack(player, attacker) + 1000 <=
                    func_ov020_02248140(opponent, -1)) {
                return 0;
            }
        }
    }
    return 1;
}
