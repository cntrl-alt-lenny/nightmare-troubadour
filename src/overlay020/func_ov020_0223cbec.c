typedef unsigned char u8;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0xa3c];
    int unkA3C;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];

extern int func_ov020_021bdbe4(int copy);
extern int Card_IsMonster(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_021ca130(int player, int cardId);
extern int func_0202af8c(int card);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c9f7c(int player);
extern int func_ov020_021ca054(int player);
extern int func_ov020_021c346c(int player, int cardId, int exceptPosition);
extern int func_ov020_0223cfc4(int player, int a);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c6078(int player, int copy);

int func_ov020_0223cbec(int player, int copy) {
    int cardId = func_ov020_021bdbe4(copy);
    int result = 0;
    int attack = 0x10;
    int set = 0x40;

    if (cardId == 0) {
        return result;
    }
    if (Card_IsMonster(cardId) == 0) {
        return result;
    }
    if (Ov020_IsCardProhibited(cardId, -1) != 0) {
        if (player == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.unkA3C = 0x10;
        }
        return 0;
    }
    if (func_ov020_021ca130(player, cardId) == 0) {
        if (player == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.unkA3C = 0x17;
        }
        return 0;
    }
    if (func_0202af8c(cardId) != 0) {
        return result;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        attack = 0x50;
    }
    if (func_ov020_021c9f7c(player) == 0) {
        attack = 0;
        if (player == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.unkA3C = 0x11;
        }
    }
    if (func_ov020_021ca054(player) == 0) {
        set = 0;
    }

    switch (cardId) {
    case 0x1386:
    case 0x1387:
    case 0x1388:
        if (func_ov020_021c346c(player, cardId, -1) < 3) {
            if (player == gOv020_DuelInfo.unk4) {
                data_ov020_0228204c.unkA3C = 0;
            }
            return 0;
        }
        if (func_ov020_0223cfc4(player, 0) == 0) {
            if (player == gOv020_DuelInfo.unk4) {
                data_ov020_0228204c.unkA3C = 0xb;
            }
            return 0;
        }
        result |= attack | set;
        return result;
    case 0x147b:
        if (data_ov020_02281058[player & 1].unk0 == 1) {
            if (Ov020_CountFreeMonsterZones(player) != 0) {
                result |= attack;
            }
        }
        break;
    }

    switch (func_ov020_021c6078(player, copy)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (Ov020_CountFreeMonsterZones(player) == 0) {
            if (player == gOv020_DuelInfo.unk4) {
                data_ov020_0228204c.unkA3C = 0xb;
            }
        } else {
            result |= attack | set;
        }
        break;
    case 5:
    case 6:
        if (func_ov020_0223cfc4(player, 0) == 0) {
            if (player == gOv020_DuelInfo.unk4) {
                data_ov020_0228204c.unkA3C = 0xb;
            }
        } else {
            if (func_ov020_021c346c(player, cardId, -1) >= 1) {
                result |= attack;
            }
            if (func_ov020_021c346c(player, 0, -1) >= 1) {
                result |= set;
            }
            if (result == 0) {
                if (player == gOv020_DuelInfo.unk4) {
                    data_ov020_0228204c.unkA3C = 0;
                }
            }
        }
        break;
    default:
        if (func_ov020_0223cfc4(player, 0) == 0) {
            if (player == gOv020_DuelInfo.unk4) {
                data_ov020_0228204c.unkA3C = 0xb;
            }
        } else {
            if (func_ov020_021c346c(player, cardId, -1) >= 2) {
                result |= attack;
            }
            if (func_ov020_021c346c(player, 0, -1) >= 2) {
                result |= set;
            }
            if (result == 0) {
                if (player == gOv020_DuelInfo.unk4) {
                    data_ov020_0228204c.unkA3C = 0;
                }
            }
        }
        break;
    }
    return result;
}
