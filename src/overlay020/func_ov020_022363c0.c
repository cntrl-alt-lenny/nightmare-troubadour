typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 18;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[8];
    int unkC;
    u8 pad10[0x7cc - 0x10];
} UnkPlayer;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x9e0 - 0x9b4];
    u32 unk9E0;
    u32 unk9E4;
    u32 unk9E8;
    u8 pad9EC[0xa04 - 0x9ec];
    int unkA04;
    u8 padA08[0xa2c - 0xa08];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];
extern int gOv020_PlayerTypes[];
extern int (*data_ov020_0227c6c8[])(int player);
extern int (*data_ov020_0227c6c4[])(int player);

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02220e5c(int event, u32 details);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern int func_ov020_02237290(int id);
extern int Ov020_CountActiveCards(int id);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);
extern int func_ov020_021bcd2c(int player, int slot, int sourceId, int sourcePlayer);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int Ov020_AiCompareBoards(int player);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern int Ov020_AskYesNo(const char *text);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void func_ov020_0222b264(int player, int slot, int skip);
extern void func_ov020_022294b0(int player, int slot, int skip);
extern void func_ov020_0222b06c(int standbyPlayer, int skip);
extern void func_ov020_021d3d54(int player, int slot, int value);
extern int func_ov020_021bdaa4(int player, int slot);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern void *Ov020_GetCardWordByCopy(int copy);
extern void func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern int func_ov020_02237218(int player, int area, int index);

int func_ov020_022363c0(void) {
    int player = data_ov020_0228204c.unk9B0;
    int flag = (func_ov020_021ca8b8(player, 0xb)->unk14 >> 0x17) & 1;
    int skip = flag != 0 || Ov020_SlotHasCurrentTurnEffect(player, 0xb, 0x137e) != 0;

    switch (data_ov020_0228204c.unk9E0) {
    case 0:
        if (skip != 0) {
            if (flag == 0) {
                func_ov020_021b8a00(player, 0x134);
            }
            data_ov020_0228204c.unk9E0 = 0xc8;
            return 0;
        }
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0xc, 0, 0, 0);
        data_ov020_0228204c.unk9E0++;
        data_ov020_0228204c.unk9E4 = 0;
        data_ov020_0228204c.unk9E8 = 0;
        return 0;
    case 1: {
        u32 i;

        for (; data_ov020_0228204c.unk9E4 < 0x2a; data_ov020_0228204c.unk9E4++) {
            if (data_ov020_0227c6c8[data_ov020_0228204c.unk9E4](player) == 0) {
                return 0;
            }
            data_ov020_0228204c.unk9E8 = 0;
        }
        for (i = 0; i < 1; i++) {
            if (data_ov020_0227c6c4[i](player) == 0) {
                return 0;
            }
            data_ov020_0228204c.unk9E8 = 0;
        }
        data_ov020_0228204c.unk9E0++;
        return 0;
    }
    case 2:
        func_ov020_02220e5c(2, 0);
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 3: {
        u32 i;

        for (i = 0; i < 1; i++) {
            if (data_ov020_0227c6c4[i](player) == 0) {
                return 0;
            }
            data_ov020_0228204c.unk9E8 = 0;
        }
        data_ov020_0228204c.unk9E0 = 0x64;
        return 0;
    }
    case 0x64:
        data_ov020_0228204c.unk9E8 = 0;
        data_ov020_0228204c.unk9E0++;
        /* fall through */
    case 0x65:
        for (; data_ov020_0228204c.unk9E8 < 10; data_ov020_0228204c.unk9E8++) {
            int slot = data_ov020_0228204c.unk9E8;

            if (func_ov020_021ca8b8(player, slot)->unk0 != 0 && func_ov020_021ca8b8(player, slot)->unkC != 0) {
                int id = func_ov020_021ca8b8(player, slot)->unk0;
                int failed = 0;

                switch (id) {
                case 0x1358:
                case 0x144a:
                    func_ov020_021ddc08(player, id, data_ov020_0228204c.unk9E8);
                    if (Ov020_CountTributableMonstersExcept(player, (u16)((player & 0xff) | ((slot & 0xff) << 8))) > 0) {
                        data_ov020_0228204c.unk9E0 = 0x78;
                        return 0;
                    }
                    failed = 1;
                    break;
                case 0x134a:
                case 0x1360:
                case 0x1381:
                case 0x13f4:
                case 0x13f9:
                case 0x1639:
                    func_ov020_021ddc08(player, id, data_ov020_0228204c.unk9E8);
                    if (data_ov020_0228104c[player & 1].unk0 <= func_ov020_02237290(id)) {
                        failed = 1;
                        break;
                    }
                    data_ov020_0228204c.unk9E0 = 0x6e;
                    return 0;
                case 0x168c:
                case 0x168d:
                case 0x168e:
                case 0x168f:
                case 0x1690:
                case 0x1691:
                case 0x1692:
                    if (Ov020_CountActiveCards(0x169f) == 0) {
                        func_ov020_021ddc08(player, id, data_ov020_0228204c.unk9E8);
                        if (data_ov020_0228104c[player & 1].unk0 <= func_ov020_02237290(id)) {
                            failed = 1;
                        } else {
                            int cost = func_ov020_02237290(id);

                            Ov020_QueueLoseLifePointsAsCost(player, cost);
                            if (func_ov020_021bcd2c(player, data_ov020_0228204c.unk9E8, 0x16a2, player) != 0 &&
                                data_ov020_0228104c[(1 - player) & 1].unk0 > cost) {
                                Ov020_QueueLoseLifePointsAsCost(1 - player, cost);
                            }
                            if (func_ov020_021bcd2c(player, data_ov020_0228204c.unk9E8, 0x16a2, 1 - player) != 0 &&
                                data_ov020_0228104c[player & 1].unk0 > cost * 2) {
                                Ov020_QueueLoseLifePointsAsCost(player, cost);
                            }
                        }
                    }
                    break;
                }
                if (failed != 0) {
                    Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                }
            }
        }
        data_ov020_0228204c.unk9E0 = 0x96;
        return 0;
    case 0x6e: {
        int id = func_ov020_021ca8b8(player, data_ov020_0228204c.unk9E8)->unk0;

        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0228204c.unkA04 = 1;
            switch (id) {
            case 0x1381:
                data_ov020_0228204c.unkA04 = data_ov020_0228104c[player & 1].unk0 > 0x1770;
                break;
            case 0x1360:
                data_ov020_0228204c.unkA04 = Ov020_AiCompareBoards(player) <= 0;
                break;
            case 0x1639:
                data_ov020_0228204c.unkA04 = Ov020_AiCompareBoards(player) < 0;
                break;
            }
            if ((~((func_ov020_021ca8b8(player, data_ov020_0228204c.unk9E8)->unk14 >> 1) & 1) &
                 (func_ov020_021ca8b8(player, data_ov020_0228204c.unk9E8)->unkC &
                  ~((func_ov020_021ca8b8(player, data_ov020_0228204c.unk9E8)->unk14 >> 5) & 1))) == 0) {
                data_ov020_0228204c.unkA04 = 0;
            }
        } else {
            char text[0x100];
            char format[0x80];

            Ov020_FormatText(format, 0xe8, Card_GetName(id));
            Ov020_FormatDialogNumber(text, format, func_ov020_02237290(id));
            Ov020_AskYesNo(text);
        }
        data_ov020_0228204c.unk9E0++;
        return 0;
    }
    case 0x6f:
        if (data_ov020_0228204c.unkA04 != 0) {
            Ov020_QueueLoseLifePointsAsCost(
                player, func_ov020_02237290(func_ov020_021ca8b8(player, data_ov020_0228204c.unk9E8)->unk0));
        } else {
            Ov020_DestroySlotBySourceId(player, data_ov020_0228204c.unk9E8, 0, 0);
        }
        data_ov020_0228204c.unk9E8++;
        data_ov020_0228204c.unk9E0 = 0x65;
        return 0;
    case 0x78: {
        char text[0x100];

        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0228204c.unkA04 = 0;
            data_ov020_0228204c.unk9E0++;
            return 0;
        }
        Ov020_FormatText(text, 0xe9, Card_GetName(func_ov020_021ca8b8(player, data_ov020_0228204c.unk9E8)->unk0));
        Ov020_AskYesNo(text);
        data_ov020_0228204c.unk9E0++;
        return 0;
    }
    case 0x79:
        if (data_ov020_0228204c.unkA04 != 0) {
            data_ov020_0228204c.unk9E0++;
            func_ov020_0222c5a4(func_ov020_02237218);
            return 0;
        }
        Ov020_DestroySlotBySourceId(player, data_ov020_0228204c.unk9E8, 0, 0);
        data_ov020_0228204c.unk9E8++;
        data_ov020_0228204c.unk9E0 = 0x65;
        return 0;
    case 0x7a:
        if (func_ov020_0222c4dc() == 0) {
            data_ov020_0228204c.unk9E0 = 0x78;
            return 0;
        }
        Ov020_TributeOwnSlot(data_ov020_0228204c.unkA2C, data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
        data_ov020_0228204c.unk9E8++;
        data_ov020_0228204c.unk9E0 = 0x65;
        return 0;
    case 0x96:
        data_ov020_0228204c.unk9E0 = 0xc8;
        return 0;
    case 0xc8: {
        int i;

        for (i = 0; i < 5; i++) {
            if (func_ov020_021ca8b8(player, i)->unk0 != 0 && func_ov020_021ca8b8(player, i)->unkC != 0) {
                switch (func_ov020_021ca8b8(player, i)->unk0) {
                case 0xff9:
                    func_ov020_0222b264(player, i, skip);
                    break;
                case 0x14ac:
                    func_ov020_022294b0(player, i, skip);
                    break;
                }
            }
        }
        func_ov020_0222b06c(player, skip);
        for (i = 5; i < 10; i++) {
            if (func_ov020_021ca8b8(player, i)->unk0 != 0 && func_ov020_021ca8b8(player, i)->unkC != 0) {
                switch (func_ov020_021ca8b8(player, i)->unk0) {
                case 0x130d:
                case 0x131a:
                    func_ov020_021d3d54(player, i, 1);
                    break;
                case 0x159c:
                    func_ov020_021d3d54(player, i, 1);
                    if (skip == 0 && ((func_ov020_021ca8b8(player, i)->unk14 >> 5) & 1) == 0 &&
                        func_ov020_021bdaa4(player, i) + 1 == 2) {
                        int copy = Ov020_GetSlotEffectValue(player, i, 0x159c);
                        int owner = ((Unk_021ca8b8 *)Ov020_GetCardWordByCopy(copy))->unk0_13;

                        func_ov020_021ddc08(player, 0x159c, i);
                        Ov020_DestroySlotBySourceId(player, i, 0, 0);
                        Ov020_QueueCommand(0x3e, (owner & 1) | 0x1e | ((copy & 0xff) << 6),
                                           (player & 1) | 0x16 | ((data_ov020_0228104c[player & 1].unkC & 0xff) << 6),
                                           0);
                    }
                    break;
                case 0x15a0:
                    func_ov020_021d3d54(player, i, 1);
                    if (skip == 0) {
                        int turns = func_ov020_021bdaa4(player, i);

                        func_ov020_021ddc08(player, func_ov020_021ca8b8(player, i)->unk0, i);
                        func_ov020_021dd8cc(player, 200 << turns, 0, 0x15a0);
                        func_ov020_021dd8cc(1 - player, 200 << turns, 1, 0x15a0);
                    }
                    break;
                case 0x15ee:
                    func_ov020_021d3d54(player, i, 1);
                    break;
                case 0x187c:
                    func_ov020_021d3d54(player, i, 1);
                    if (skip == 0 && ((func_ov020_021ca8b8(player, i)->unk14 >> 5) & 1) == 0 &&
                        func_ov020_021bdaa4(player, i) + 1 == 2) {
                        func_ov020_021ddc08(player, 0x187c, i);
                        Ov020_DestroySlotBySourceId(player, i, 0, 0);
                    }
                    break;
                }
            }
        }
        for (i = 5; i < 10; i++) {
            if (func_ov020_021ca8b8(1 - player, i)->unk0 != 0 && func_ov020_021ca8b8(1 - player, i)->unkC != 0) {
                switch (func_ov020_021ca8b8(1 - player, i)->unk0) {
                case 0x1286: {
                    int equipped = Ov020_GetEquippedSlot(1 - player, i);
                    int targetPlayer = equipped & 0xff;
                    int targetSlot = ((u16)equipped >> 8) & 0xff;

                    if (equipped != 0xffff && func_ov020_021bcb5c(targetPlayer, targetSlot, 1 - player, i) == 10) {
                        func_ov020_021d3e44(1 - player, i, 1);
                    }
                    break;
                }
                }
            }
        }
        data_ov020_0228204c.unk9E0++;
        return 0;
    }
    }
    return 1;
}
