typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[1];
    u8 pad15C[0x670];
} UnkPlayer;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    int localPlayer;
    int unk8;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9b8];
    int unk9B8;
    u8 pad9BC[0xa3c - 0x9bc];
    int unkA3C;
} Unk_0228204c;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_021ca130(int player, int cardId);
extern u32 Card_GetType(int id);
extern int func_ov020_021c3160(int player, int cardId);
extern int func_ov020_021ef050(int player, int handIndex, int id);
extern int func_ov020_021ca0fc(int player);
extern int Ov020_IsSpellTrapSetBlocked(int cardId);
extern int func_0202af8c(int card);
extern int func_ov020_0223c49c(int player, int copy);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_0223cbec(int player, int copy);
extern int func_0202a464(int id);
extern u32 Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int func_ov020_0222cf80(int id, int player, int handIndex) {
    Ov020CardWord *entry = &data_ov020_0228104c[player & 1].hand[handIndex];
    int actions;
    int copy = entry->player + (entry->index << 1);

    actions = 0;
    if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        return 0;
    }
    if (Ov020_IsCardProhibited(id, -1)) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0228204c.unkA3C = 0x10;
        }
        return 0;
    }
    if (!func_ov020_021ca130(player, id)) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0228204c.unkA3C = 0x17;
        }
        return 0;
    }
    switch (data_ov020_0228204c.unk9B8) {
    case 2:
    case 4:
        switch (Card_GetType(id)) {
        case 0x16:
        case 0x17:
            if (func_ov020_021c3160(player, id)) {
                if (func_ov020_021ef050(player, handIndex, id)) {
                    actions |= 8;
                }
                if (func_ov020_021ca0fc(player)) {
                    if (!Ov020_IsSpellTrapSetBlocked(id)) {
                        actions |= 0x80;
                    }
                }
            } else {
                data_ov020_0228204c.unkA3C = 0xc;
            }
            break;
        default:
            if (func_0202af8c(id)) {
                data_ov020_0228204c.unkA3C = 0xd;
                actions |= func_ov020_0223c49c(player, copy);
            } else if (!((func_ov020_021ca8b8(player, 0xb)->unk14 >> 17) & 1)) {
                actions |= func_ov020_0223cbec(player, copy);
                actions |= func_ov020_0223c49c(player, copy);
            } else {
                data_ov020_0228204c.unkA3C = 2;
                actions |= func_ov020_0223c49c(player, copy);
            }
            if (func_0202a464(id)) {
                if (func_ov020_021ef050(player, handIndex, id)) {
                    actions |= 8;
                }
            }
            break;
        }
        break;
    case 3:
        switch (Card_GetType(id)) {
        case 0x16:
            if (Card_GetIcon(id) != 5) {
                data_ov020_0228204c.unkA3C = 5;
            } else if (func_ov020_021c3160(player, id)) {
                if (func_ov020_021ef050(player, handIndex, id)) {
                    actions |= 8;
                }
            } else {
                data_ov020_0228204c.unkA3C = 0xc;
            }
            break;
        case 0x17:
            data_ov020_0228204c.unkA3C = 0xf;
            if (func_ov020_021ef050(player, handIndex, id)) {
                actions |= 8;
            }
            break;
        default:
            data_ov020_0228204c.unkA3C = 6;
            break;
        }
        break;
    }
    if (!Card_IsMonster(id)) {
        if (Ov020_SlotHasEffect(0, 0xb, 0x1407)) {
            actions &= ~0x88;
        }
    }
    return actions;
}
