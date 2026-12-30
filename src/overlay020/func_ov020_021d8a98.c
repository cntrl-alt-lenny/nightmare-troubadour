typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
    u32 unkF9C;
} Unk_0228104c;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Ov020Node;

extern Unk_0228104c data_ov020_0228104c;
extern Ov020Node data_ov020_022821f4[];

extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern u32 Card_GetType(int id);
extern int func_ov020_021c0420(int player, int slot, int check);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsToon(int id);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021c006c(int player, int slot, int cardId, int sourceSlot, int check);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Card_IsSpirit(int id);
extern int func_ov020_021bbe8c(Ov020Node *node, int a);

void func_ov020_021d8a98(int player, int slot, int mode, int sourceCardId, int check) {
    int cardId;
    int side;
    int i;
    int target;
    int targetPlayer;
    int targetSlot;
    int index;
    int source;
    Ov020Node *node;

    cardId = Ov020_GetRawCardIdAt(player, slot, 0);
    if (Card_GetType(sourceCardId) == 0x16 && func_ov020_021c0420(player, slot, check) != 0) {
        return;
    }
    if (cardId == 0) {
        return;
    }
    if (data_ov020_0228104c.unkF9C & (1 << (slot + player * 16))) {
        return;
    }
    data_ov020_0228104c.unkF9C |= 1 << (slot + player * 16);

    switch (cardId) {
    case 0x12be:
        if (mode != 0) {
            for (side = 0; side < 2; side++) {
                for (i = 0; i < 5; i++) {
                    if ((func_ov020_021ca8b8(side, i)->unkC &
                         ~((func_ov020_021ca8b8(side, i)->unk14 >> 5) & 1) &
                         ~((func_ov020_021ca8b8(side, i)->unk14 >> 1) & 1)) != 0 &&
                        Card_IsToon(func_ov020_021ca8b8(side, i)->id) != 0) {
                        func_ov020_021d8a98(side, i, 1, 0, side != player);
                    }
                }
            }
        }
        break;
    case 0x137d:
    case 0x16a2:
    case 0x1768:
    case 0x17b7:
        if ((func_ov020_021ca8b8(player, slot)->unkC &
             ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) &
             ~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1)) != 0) {
            target = Ov020_GetEquippedSlot(player, slot);
            if (target != 0xffff) {
                targetPlayer = (u8)target;
                targetSlot = (u8)(target >> 8);
                if (func_ov020_021ca8b8(targetPlayer, targetSlot)->id != 0 &&
                    func_ov020_021c006c(targetPlayer, targetSlot, cardId, slot, 1) != 0) {
                    func_ov020_021d8a98(targetPlayer, targetSlot, 1, cardId, targetPlayer != player);
                }
            }
        }
        break;
    case 0x1366:
    case 0x1880:
    case 0x1881:
        if (mode == 0) {
            break;
        }
        /* fall through */
    case 0x12d3:
    case 0x15e6:
    case 0x1625:
        if ((func_ov020_021ca8b8(player, slot)->unkC &
             ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) &
             ~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1)) != 0) {
            target = Ov020_GetEquippedSlot(player, slot);
            if (target != 0xffff) {
                targetPlayer = (u8)target;
                targetSlot = (u8)(target >> 8);
                if (func_ov020_021ca8b8(targetPlayer, targetSlot)->id != 0 &&
                    func_ov020_021ca8b8(targetPlayer, targetSlot)->unkC != 0) {
                    switch (cardId) {
                    case 0x1625:
                    case 0x1880:
                    case 0x1881:
                        func_ov020_021d8a98(targetPlayer, targetSlot, 0, cardId, targetPlayer != player);
                        break;
                    default:
                        if (func_ov020_021c006c(targetPlayer, targetSlot, cardId, slot, 1) != 0) {
                            func_ov020_021d8a98(targetPlayer, targetSlot, mode, cardId, targetPlayer != player);
                        }
                        break;
                    }
                }
            }
        }
        break;
    case 0x1468:
    case 0x1497:
    case 0x1498:
    case 0x1499:
    case 0x149a:
        if (slot >= 5 && func_ov020_021ca8b8(player, slot)->unkC != 0 &&
            func_ov020_021c45c8(player, 0x1468) != 0) {
            for (i = 5; i < 10; i++) {
                if (i != slot && func_ov020_021ca8b8(player, i)->id != 0 &&
                    func_ov020_021ca8b8(player, i)->unkC != 0) {
                    switch (func_ov020_021ca8b8(player, i)->id) {
                    case 0x1468:
                    case 0x1497:
                    case 0x1498:
                    case 0x1499:
                    case 0x149a:
                        func_ov020_021d8a98(player, i, 1, 0x1468, 0);
                        break;
                    }
                }
            }
        }
        break;
    case 0x150e:
        if (slot >= 5 &&
            (func_ov020_021ca8b8(player, slot)->unkC &
             ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) &
             ~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1)) != 0) {
            for (side = 0; side < 2; side++) {
                for (i = 0; i < 5; i++) {
                    if (func_ov020_021ca8b8(side, i)->unkC != 0 &&
                        Card_IsSpirit(func_ov020_021ca8b8(side, i)->id) != 0) {
                        func_ov020_021d8a98(side, i, 0, 0x150e, side != player);
                    }
                }
            }
        }
        break;
    }

    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        node = &data_ov020_022821f4[index];
        index = node->unk6;
        if (func_ov020_021bbe8c(node, mode) != 0) {
            source = node->unk0;
            targetPlayer = (u8)source;
            targetSlot = (u8)((u16)source >> 8);
            func_ov020_021d8a98(targetPlayer, targetSlot, 1, 0, targetPlayer != player);
        }
    }
}
