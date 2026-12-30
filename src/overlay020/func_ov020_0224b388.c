typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    int unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 0x4];
} UnkPlayer;

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_GetSlotAttack(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);
extern int Ov020_CountMonstersInGrave(int player);
extern int Card_GetAttack(int id);
extern int Ov020_CountFaceUpMonstersOfType(int player, int type);
extern int func_ov020_021c2248(int player, int slot, int mode);

#define AT_LEAST_ZERO(x) ((x) < 0 ? 0 : (x))

int func_ov020_0224b388(Ov020Effect *effect) {
    if (effect->unk2_6 == 0x14) {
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
            if (func_ov020_021ca8b8(other, otherSlot)->unk8 != 0) {
                func_ov020_021c6fc0(other, otherSlot);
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
            attackChange = -Card_GetAttack(func_ov020_021ca8b8(other, otherSlot)->id) / 2;
            break;
        case 0x14be:
            attackChange = -data_ov020_0228104c[effect->player & 1].unk0;
            break;
        case 0x1882:
            attackChange = Ov020_CountFaceUpMonstersOfType(side, 11) * 200;
            break;
        }

        if (direct) {
            int i;
            int count = 0;

            for (i = 0; i <= 4; i++) {
                count += func_ov020_021c2248(player, i, 1);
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
                int defending = func_ov020_021ca8b8(side, otherSlot)->unk8;
                int attack = Ov020_GetSlotAttack(1 - side, slot);
                int value;
                int change;

                if (defending) {
                    value = func_ov020_021c6fc0(side, otherSlot);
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
                int defending = func_ov020_021ca8b8(1 - side, otherSlot)->unk8;
                int attack = Ov020_GetSlotAttack(side, slot);
                int value;
                int change;

                if (defending) {
                    value = func_ov020_021c6fc0(1 - side, otherSlot);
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
