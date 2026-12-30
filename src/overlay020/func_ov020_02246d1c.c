typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b8];
    int unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_02244818(int player, int id);
extern int Ov020_AiCompareBoards(int player);
extern int Ov020_AiHasCardInHandOrField(int player, int cardId);
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_CountInHand(int player, int cardId);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int func_ov020_021c2f5c(int player, int a);
extern int func_ov020_021c2fe0(int player);
extern int func_ov020_021c2d98(int cardId);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_CountMonsters(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bfe00(int player, int slot, int cardId);

static inline int IsOnlyInHandOrGrave(int player, int cardId) {
    return func_ov020_021c45c8(player, cardId) == 0 &&
           Ov020_CountInHand(player, cardId) + Ov020_CountInGraveByExactId(player, cardId) > 0;
}

int func_ov020_02246d1c(int player, int level, int cardId) {
    int slot;

    switch (cardId) {
    case 0xfb7:
    case 0xfb8:
    case 0xfb9:
    case 0xfba:
    case 0xfbb:
        return func_ov020_02244818(player, 0x1645) == 0;
    case 0x1386:
    case 0x1387:
    case 0x1388:
    case 0x16ec:
        return 1;
    }

    if (level > 0) {
        switch (cardId) {
        case 0x10f6:
        case 0x10f7:
        case 0x1102:
        case 0x1246:
        case 0x1281:
        case 0x12be:
        case 0x12ea:
        case 0x12ec:
        case 0x12fc:
        case 0x12fe:
        case 0x12ff:
        case 0x1317:
        case 0x131b:
        case 0x1322:
        case 0x1468:
        case 0x14f0:
            return 1;
        case 0x1331:
            if (Ov020_AiCompareBoards(player) > 0) {
                return 1;
            }
            break;
        case 0xfd6:
        case 0x11e4:
            if (level == 1) {
                return 1;
            }
            break;
        case 0x179a:
            if (data_ov020_0228204c.unk9B8 == 5) {
                return 1;
            }
            break;
        }
    }

    if (level > 1) {
        switch (cardId) {
        case 0xfe0:
            return Ov020_AiHasCardInHandOrField(player, 0x12c5) == 0;
        case 0x12bb:
        case 0x157b:
            return Ov020_CountMonstersWithFilters(1 - player, 1, 0) == 0;
        case 0x11ed:
            return IsOnlyInHandOrGrave(1 - player, 0x1102);
        case 0xfce:
            return IsOnlyInHandOrGrave(1 - player, 0x10ef);
        case 0x1152:
            return func_ov020_021c2f5c(player, 0x16) == 0;
        case 0x100c:
            return func_ov020_021c2f5c(player, 0x17) == 0;
        case 0x1086:
        case 0x10b0:
        case 0x11f0:
            return func_ov020_021c2fe0(1 - player) == 0;
        case 0x12a8:
        case 0x13cd:
        case 0x1706:
        case 0x1709:
            if (func_ov020_021c2d98(0x10f4) == 0 &&
                Ov020_CountInHand(player, 0x10f4) + Ov020_CountInGraveByExactId(player, 0x10f4) > 0) {
                return 1;
            }
            return 0;
        case 0x1129:
        case 0x1133:
        case 0x1134:
        case 0x114c:
        case 0x118e:
        case 0x1221:
            return Ov020_CountActiveCards(0x140e) == 0;
        case 0xfb6:
            return Ov020_AiCompareBoards(player) > 0;
        case 0x147a:
            return Ov020_CountFaceUpCardsOf(player, 0x146f) == 0;
        case 0x14cb:
            return Ov020_CountMonsters(1 - player) == 0;
        case 0x179a:
            return Ov020_CountInGraveByExactId(player, 0x179a) > 0;
        case 0x118a:
            return Ov020_AiHasCardInHandOrField(player, 0x142a) == 0;
        case 0x1298:
            for (slot = 5; slot < 10; slot++) {
                if (func_ov020_021bfe00(1 - player, slot, func_ov020_021ca8b8(1 - player, slot)->id) != 0) {
                    return 0;
                }
            }
            for (slot = 5; slot < 10; slot++) {
                if (func_ov020_021bfe00(player, slot, func_ov020_021ca8b8(player, slot)->id) != 0) {
                    return 1;
                }
            }
            break;
        }
    }
    return 0;
}
