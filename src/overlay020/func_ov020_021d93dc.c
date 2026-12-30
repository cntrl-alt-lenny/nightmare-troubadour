typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef union {
    u32 raw;
    struct {
        u32 copy : 8;
        u32 controller : 1;
        u32 slot : 4;
        u32 unk0_13 : 1;
        u32 unk0_14 : 1;
        u32 unk0_15 : 1;
        u32 unk0_16 : 1;
        u32 sourcePlayer : 1;
        u32 destination : 4;
        u32 unk0_22 : 1;
        u32 unk0_23 : 9;
    } bits;
} UnkEvent;

typedef struct Ov020Node Ov020Node;

typedef struct {
    u8 pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int turnCount;
    u32 phase;
} Unk_0228204c;

extern Unk_0228104c data_ov020_0228104c;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_GetEquippedSlot(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u16 func_ov020_021bc960(int sourcePlayer, int sourceSlot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int Card_IsMonster(int id);
extern int func_0202c180(int id);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int Card_IsRitualMonster(int id);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021da624(Ov020Node *node, UnkEvent *event);
extern int func_ov020_021bc058(Unk_021ca8b8 *card, int (*callback)(Ov020Node *node, UnkEvent *event), UnkEvent *event);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern void func_ov020_021ddbbc(int player, int area, u16 cardId, int index);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int func_ov020_021c6c50(int player, int slot);
extern u32 Card_GetType(int id);

void func_ov020_021d93dc(UnkEvent event, Unk_021ca8b8 *card, int flags) {
    int controller = event.bits.controller;
    int slot = event.bits.slot;
    int id = card->id;
    int opposing = event.bits.sourcePlayer != controller;
    int unk22Clear = event.bits.unk0_22 == 0;
    int toGrave = event.bits.destination == 0xe;
    int unk14 = event.bits.unk0_14;
    int unk15 = event.bits.unk0_15;
    int flag18 = (flags & 0x40000) != 0;
    int flag19 = (flags & 0x80000) != 0;
    int flag20 = (flags & 0x100000) != 0;
    int result = 0;
    int allowed;
    int side;

    switch (id) {
    case 0xfd6:
    case 0x10d6:
    case 0x10dd:
    case 0x10df:
    case 0x10e0:
    case 0x10e7:
    case 0x11e4:
    case 0x13e9:
    case 0x1467:
    case 0x15b9:
    case 0x16cc:
    case 0x17a5:
        result = unk22Clear && toGrave;
        break;
    case 0x12a4:
        result = unk22Clear && toGrave && card->player == controller;
        break;
    case 0x1174:
    case 0x133b:
        result = unk22Clear && toGrave && ((card->unk14 >> 4) & 1);
        break;
    case 0x1185:
    case 0x12a2:
    case 0x1309:
    case 0x13e3:
    case 0x1687:
    case 0x16f5:
        result = toGrave;
        break;
    case 0x165c:
        result = flag18 && unk14 && toGrave && Ov020_GetEquippedSlot(controller, slot) != 0xffff &&
                 !(data_ov020_0228104c.unkF98 & 1);
        break;
    case 0x14e9:
    case 0x163f:
        result = unk14 && toGrave;
        break;
    case 0x130b:
    case 0x1333:
    case 0x1335:
    case 0x1339:
    case 0x133a:
    case 0x133c:
    case 0x133e:
    case 0x133f:
    case 0x1342:
    case 0x139d:
    case 0x139e:
    case 0x13c7:
    case 0x14dd:
    case 0x14f6:
    case 0x152f:
    case 0x156c:
    case 0x156d:
    case 0x1642:
    case 0x16c7:
    case 0x16c8:
    case 0x17e5:
    case 0x17e6:
    case 0x18c5:
        result = unk15 && unk14 && toGrave;
        break;
    case 0x18aa:
        result = unk22Clear && unk14 && toGrave;
        break;
    case 0x13ad:
    case 0x13b0:
    case 0x13b4:
        if (unk15 && unk14) {
            result = 2;
        }
        break;
    case 0x1543:
    case 0x1544:
        result = card->unkC == 0 && unk14 && toGrave;
        break;
    case 0x18d7:
        if (card->unkC == 0 && unk14 && !((func_ov020_021ca8b8(controller, slot)->unk14 >> 5) & 1)) {
            result = 3;
        }
        break;
    case 0x150d:
        if (flag18 && unk14 && Ov020_GetEquippedSlot(controller, slot) != 0xffff &&
            !((func_ov020_021ca8b8(controller, slot)->unk14 >> 5) & 1)) {
            result = 3;
        }
        break;
    case 0x1514:
        if (flag18 && unk14 && Ov020_GetEquippedSlot(controller, slot) != 0xffff &&
            !(data_ov020_0228104c.unkF98 & 1) &&
            !((func_ov020_021ca8b8(controller, slot)->unk14 >> 5) & 1)) {
            result = 3;
        }
        break;
    case 0x1294:
        if (unk14) {
            result = 2;
        }
        break;
    case 0x183d:
        if (card->unkC != 0 && unk22Clear) {
            result = 2;
        }
        break;
    case 0x1841:
        if (flag20 && toGrave && controller == card->player &&
            controller == (func_ov020_021bc960(controller, slot) & 0xff)) {
            result = 1;
        }
        break;
    case 0x1842:
        result = flag19 && toGrave;
        break;
    case 0x13a1:
        if (card->unkC != 0 && event.bits.destination == 0xd) {
            int player = card->player;

            func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | 0x364d0000 | (id & 0xffff),
                                (u16)(player + card->index * 2), event.raw);
        }
        break;
    }

    if (!unk15 && unk14 && toGrave && slot < 5 && Card_IsMonster(id) && func_0202c180(id)) {
        for (side = 0; side < 2; side++) {
            if (func_ov020_021c4a40(side, 10, 0x169f)) {
                func_ov020_021e04ec((((u32)side << 31) & 0x80000000) | 0x36000000 |
                                        (((card->player != side) << 24) & 0x1000000) | 0x2a169f,
                                    (u16)(func_ov020_021ca8b8(side, 10)->player +
                                          func_ov020_021ca8b8(side, 10)->index * 2),
                                    event.raw);
            }
        }
    }
    if (!unk15 && unk14 && toGrave && slot < 5 && Card_IsRitualMonster(id)) {
        for (side = 0; side < 2; side++) {
            if (func_ov020_021c4a40(side, 10, 0x187f)) {
                func_ov020_021e04ec((((u32)side << 31) & 0x80000000) | 0x36000000 |
                                        (((card->player != side) << 24) & 0x1000000) | 0x2a187f,
                                    (u16)(func_ov020_021ca8b8(side, 10)->player +
                                          func_ov020_021ca8b8(side, 10)->index * 2),
                                    event.raw);
            }
        }
    }
    if (unk15 && toGrave && func_ov020_021c45c8(1 - controller, 0x18d1)) {
        func_ov020_021bc058(card, func_ov020_021da624, &event);
    }

    allowed = !Ov020_IsCardProhibited(id, card->player + card->index * 2);
    switch (id) {
    case 0x14a5:
        if (allowed && toGrave) {
            func_ov020_021ddbbc(card->player, 14, card->id, (u16)(card->player + card->index * 2));
            Ov020_QueueAddPlayerEffect(card->player, (u16)id, 1, (u16)(card->player + card->index * 2));
        }
        break;
    case 0x1670:
    case 0x1671:
    case 0x1672:
        if (unk14) {
            func_ov020_021dd8cc(controller, 300, 0, 0x1670);
        }
        break;
    case 0x16f9:
        if (toGrave) {
            Ov020_QueueAddPlayerEffect(card->player, (u16)id, 1, (u16)(card->player + card->index * 2));
        }
        break;
    case 0x13a6:
        if (unk22Clear && unk14 && toGrave && slot < 5 &&
            !func_ov020_021bc208(card->player, 11, card->id, 5)) {
            Ov020_QueueAddPlayerEffect(card->player, (u16)card->id, 1, (u16)(card->player + card->index * 2));
        }
        break;
    case 0x1466:
        if (controller == card->player && slot < 5 && unk14 && toGrave && opposing) {
            Ov020_QueueAddPlayerEffect(controller, (u16)id, 1, (u16)(card->player + card->index * 2));
        }
        break;
    case 0x1522:
        if (controller == card->player && slot < 5 && !unk15 && unk14 && toGrave && opposing) {
            int turns;

            if (card->player == data_ov020_0228204c.turnPlayer) {
                turns = (data_ov020_0228204c.phase != 0) << 1;
            } else {
                turns = 1;
            }
            Ov020_QueueAddPlayerEffect(controller, (u16)id, (u16)(((u8)(turns & 0xf) << 4) | 1),
                                       (u16)(card->player + card->index * 2));
        }
        break;
    case 0x185c:
        if (slot < 5 && !unk15 && unk14 && toGrave) {
            int turns;

            if (card->player == data_ov020_0228204c.turnPlayer) {
                turns = (data_ov020_0228204c.phase != 0) << 1;
            } else {
                turns = 1;
            }
            Ov020_QueueAddPlayerEffect(card->player, (u16)id, (u16)(((u8)(turns & 0xf) << 4) | 1),
                                       (u16)(card->player + card->index * 2));
        }
        break;
    }

    if (unk14 && Ov020_CountFaceUpCardsOf(controller, 0x1782) && func_ov020_021c45c8(controller, 0x1843)) {
        int player;
        int i;
        int type;

        if (!unk15) {
            type = func_ov020_021c6c50(controller, slot);
        } else {
            type = Card_GetType(id);
            for (player = 0; player < 2; player++) {
                for (i = 5; i < 10; i++) {
                    if (func_ov020_021c4a40(player, i, 0x1357)) {
                        type = func_ov020_021ca8b8(player, i)->unk10;
                    }
                }
            }
        }
        if (type == 0x11) {
            Ov020_QueueAddPlayerEffect(controller, 0x1843, 1, 0);
        }
    }

    switch (result) {
    case 1:
        func_ov020_021e04ec((((u32)card->player << 31) & 0x80000000) |
                                (((event.bits.unk0_15 ? 0x16 : 0x1b) << 25) & 0x7e000000) | 0x4e0000 |
                                (id & 0xffff),
                            (u16)(card->player + card->index * 2), event.raw);
        return;
    case 2:
        func_ov020_021e04ec((((u32)controller << 31) & 0x80000000) |
                                (((event.bits.unk0_15 ? 0x16 : 0x1b) << 25) & 0x7e000000) | 0x500000 |
                                (id & 0xffff),
                            (u16)(card->player + card->index * 2), event.raw);
        return;
    case 3:
        func_ov020_021e04ec((((u32)controller << 31) & 0x80000000) |
                                (((event.bits.unk0_15 ? 0x16 : 0x1b) << 25) & 0x7e000000) | 0x200000 |
                                (((u32)slot << 16) & 0x1f0000) | (id & 0xffff),
                            (u16)(card->player + card->index * 2), event.raw);
        return;
    }
}
