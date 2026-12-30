typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[4];
    int unk9B8;
    u8 pad9BC[0x80];
    int unkA3C;
} Unk_0228204c;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021bdbe4(int copy);
extern int Card_IsMonster(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021ca130(int player, int cardId);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_0223da58(int player, int id);
extern int func_ov020_021bde6c(int player, int copy);
extern int func_ov020_0223d9b8(int player, int id);
extern int func_ov020_0223d85c(int player);
extern int func_ov020_0223d6f0(int player);
extern int func_ov020_0223d17c(int player, int card);
extern int func_ov020_0223d050(int player, int card);
extern int func_ov020_0223d640(int player);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int func_ov020_0223d594(int player);
extern int func_ov020_0223d420(int player, int cardId);
extern int Ov020_HasFaceUpToonWorld(int arg);
extern int func_ov020_021c6078(int player, int copy);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern int func_ov020_0223cfc4(int player, int a);

int func_ov020_0223c49c(int player, int copy) {
    int id;
    int flags;

    id = func_ov020_021bdbe4(copy);
    flags = 0;
    if (id == 0) {
        return flags;
    }
    if (Card_IsMonster(id) == 0) {
        return flags;
    }
    if (Ov020_IsCardProhibited(id, -1) != 0) {
        if (player == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.unkA3C = 0x10;
        }
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0) {
        if (player == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.unkA3C = 0x11;
        }
        return 0;
    }

    switch (id) {
    case 0x112e:
    case 0x128c:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        if (data_ov020_0228204c.unk9B8 != 2 && data_ov020_0228204c.unk9B8 != 4) {
            return 0;
        }
        if (data_ov020_0228204c.unk9B0 != player) {
            return 0;
        }
        break;
    default:
        if (func_ov020_021ca130(player, id) == 0) {
            if (player == gOv020_DuelInfo.unk4) {
                data_ov020_0228204c.unkA3C = 0x17;
            }
            return 0;
        }
        break;
    }

    switch (id) {
    case 0x1488:
        if (Ov020_CountFreeMonsterZones(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x1299:
        if (Ov020_CountFreeMonsterZones(player) != 0) {
            if (Ov020_CountMonsters(player) + 1 < Ov020_CountMonsters(1 - player)) {
                flags |= 4;
            }
        }
        break;
    case 0xfde:
    case 0xfdf:
    case 0xfe9:
        if (func_ov020_0223da58(player, id) != 0) {
            flags |= 4;
        }
        break;
    case 0x112e:
    case 0x128c:
        if (func_ov020_021bde6c(player, copy) >= 0) {
            if (func_ov020_0223d9b8(player, id) != 0) {
                flags |= 4;
            }
        }
        break;
    case 0x111c:
        if (func_ov020_0223d85c(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x138a:
        if (func_ov020_0223d6f0(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x1466:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case 0x16c5:
    case 0x16c6:
    case 0x16c7:
    case 0x16c8:
        if (func_ov020_0223d17c(player, (u16)id) != 0) {
            flags |= 4;
        }
        break;
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
        if (func_ov020_0223d050(player, (u16)id) != 0) {
            flags |= 4;
        }
        break;
    case 0x13e9:
        if (func_ov020_0223d640(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x14fc:
        if (Ov020_CountFreeMonsterZones(player) != 0) {
            if (Ov020_CountFaceUpCardsOf(player, 0x1414) != 0) {
                flags |= 4;
            }
        }
        break;
    case 0x1578:
        if (func_ov020_0223d594(player) != 0) {
            flags |= 4;
        }
        break;
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        if (func_ov020_0223d420(player, id) != 0) {
            flags |= 4;
        }
        break;
    case 0x127d:
    case 0x127e:
    case 0x127f:
    case 0x12a5:
    case 0x154a:
        if (Ov020_HasFaceUpToonWorld(player) == 0) {
            return 0;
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
                flags |= 4;
            }
            break;
        case 5:
        case 6:
            if (Ov020_CountTributableMonstersExcept(player, -1) < 1) {
                if (player == gOv020_DuelInfo.unk4) {
                    data_ov020_0228204c.unkA3C = 0;
                }
            } else if (func_ov020_0223cfc4(player, 1) == 0) {
                if (player == gOv020_DuelInfo.unk4) {
                    data_ov020_0228204c.unkA3C = 0xb;
                }
            } else {
                flags |= 4;
            }
            break;
        default:
            if (Ov020_CountTributableMonstersExcept(player, -1) < 2) {
                if (player == gOv020_DuelInfo.unk4) {
                    data_ov020_0228204c.unkA3C = 0;
                }
            } else if (func_ov020_0223cfc4(player, 1) == 0) {
                if (player == gOv020_DuelInfo.unk4) {
                    data_ov020_0228204c.unkA3C = 0xb;
                }
            } else {
                flags |= 4;
            }
            break;
        }
        break;
    }
    return flags;
}
