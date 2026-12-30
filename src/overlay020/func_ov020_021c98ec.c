typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern short data_ov020_02276618[][24];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0420(int a, int b, int c);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021c63d4(int a, int b, int c);
extern int Card_IsGravekeeper(int id);

u32 func_ov020_021c98ec(int side, int index, int other, int slot) {
    int id = func_ov020_021ca8b8(side, index)->unk0;
    int attack = 0;
    int defense = 0;

    if (func_ov020_021c0420(other, slot, other != side) != 0) {
        return 0;
    }
    switch (id) {
    case 0x1323:
        if (func_ov020_021ca8b8(other, slot)->unk8 != 0) {
            defense += 500;
        }
        break;
    case 0x10f0:
    case 0x10f1:
    case 0x10f2:
    case 0x10f3:
    case 0x10f4:
    case 0x10f5: {
        int kind = func_ov020_021c6c50(other, slot);

        if (kind != 0 && kind < 21) {
            int value = data_ov020_02276618[id - 0x10f0][kind];

            attack += value;
            defense += value;
        }
        break;
    }
    case 0x183f:
        if (func_ov020_021c6c50(other, slot) == 16) {
            attack += 200;
            defense += 200;
        }
        break;
    case 0x1344:
        if (func_ov020_021c63d4(other, slot, 5) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1345:
        if (func_ov020_021c63d4(other, slot, 3) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1346:
        if (func_ov020_021c63d4(other, slot, 4) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1347:
        if (func_ov020_021c63d4(other, slot, 6) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1348:
        if (func_ov020_021c63d4(other, slot, 1) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x1349:
        if (func_ov020_021c63d4(other, slot, 2) != 0) {
            attack += 500;
            defense -= 400;
        }
        break;
    case 0x150b:
        if (func_ov020_021c63d4(other, slot, 3) != 0) {
            attack += 200;
            defense += 200;
        }
        break;
    case 0x159d:
        if (Card_IsGravekeeper(func_ov020_021ca8b8(other, slot)->unk0) != 0) {
            attack += 500;
            defense += 500;
        }
        break;
    }
    return (u16)attack | ((u16)defense << 16);
}
