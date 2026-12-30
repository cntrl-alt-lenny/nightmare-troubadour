#include "../game/ov020_player.h"

extern short data_ov020_02273ff4[][24];
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern int func_ov020_021c4a50(int player, int slot);
extern int func_ov020_021c41d4(int a, int b, int c);
extern int Card_IsGravekeeper(int id);

u32 func_ov020_021c76ec(int side, int index, int other, int slot) {
    int id = Ov020_GetSlot(side, index)->card.id;
    int attack = 0;
    int defense = 0;

    if (Ov020_IsUnaffectedBySpell(other, slot, other != side) != 0) {
        return 0;
    }
    switch (id) {
    case 0x1323:
        if (Ov020_GetSlot(other, slot)->battlePosition != 0) {
            defense += 500;
        }
        break;
    case 0x10f0:
    case 0x10f1:
    case 0x10f2:
    case 0x10f3:
    case 0x10f4:
    case 0x10f5: {
        int kind = func_ov020_021c4a50(other, slot);

        if (kind != 0 && kind < 21) {
            int value = data_ov020_02273ff4[id - 0x10f0][kind];

            attack += value;
            defense += value;
        }
        break;
    }
    case 0x183f:
        if (func_ov020_021c4a50(other, slot) == 16) {
            attack += 200;
            defense += 200;
        }
        break;
    case 0x1344:
        if (func_ov020_021c41d4(other, slot, 5) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1345:
        if (func_ov020_021c41d4(other, slot, 3) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1346:
        if (func_ov020_021c41d4(other, slot, 4) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1347:
        if (func_ov020_021c41d4(other, slot, 6) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1348:
        if (func_ov020_021c41d4(other, slot, 1) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1349:
        if (func_ov020_021c41d4(other, slot, 2) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x150b:
        if (func_ov020_021c41d4(other, slot, 3) != 0) {
            attack += 200;
            defense += 200;
        }
        break;
    case 0x159d:
        if (Card_IsGravekeeper(Ov020_GetSlot(other, slot)->card.id) != 0) {
            attack += 500;
            defense += 500;
        }
        break;
    }
    return (u16)attack | ((u16)defense << 16);
}
