typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 11;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern u32 Card_GetType(int id);
extern int func_ov020_021c45c8(int player, int cardId);

int func_ov020_021edb44(Ov020Effect *effect) {
    int side = effect->player ^ effect->swapPlayer;
    int cost = 0;

    if (Card_GetType(effect->id) == 0x16 && effect->category == 0) {
        if (func_ov020_021c45c8(side, 0x17a3) != 0) {
            return cost;
        }
    }
    switch (effect->id) {
    case 0x14be:
        cost = 100;
        break;
    case 0x11cf:
    case 0x12f3:
    case 0x16a4:
    case 0x184d:
        cost = 500;
        break;
    case 0x1295:
    case 0x12c3:
    case 0x1366:
    case 0x1684:
    case 0x17a7:
    case 0x1880:
    case 0x1881:
        cost = 800;
        break;
    case 0x1138:
    case 0x12be:
    case 0x12ff:
    case 0x1324:
    case 0x1325:
    case 0x1393:
    case 0x14f0:
    case 0x159f:
    case 0x15b5:
    case 0x15ff:
    case 0x1619:
    case 0x166c:
    case 0x16e4:
    case 0x1766:
    case 0x17f4:
        cost = 1000;
        break;
    case 0x15e6:
        cost = 1500;
        break;
    case 0x1190:
    case 0x13a7:
    case 0x169c:
    case 0x1712:
        cost = 2000;
        break;
    case 0x114a:
        cost = 5000;
        break;
    case 0x12de:
    case 0x12fd:
    case 0x1679:
    case 0x17be:
        cost = data_ov020_0228104c[side & 1].unk0 >> 1;
        break;
    case 0x10df:
    case 0x10e7:
    case 0x1367:
    case 0x169d:
        if (effect->category != 0) {
            cost = 500;
        }
        break;
    case 0x1599:
    case 0x16d5:
    case 0x18d2:
        if (effect->category != 0) {
            cost = 300;
        }
        break;
    case 0x1628:
        if (effect->category != 0) {
            cost = 100;
        }
        break;
    case 0x11a0:
        cost = 3000;
        break;
    }
    return cost;
}
