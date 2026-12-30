typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    int unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int direct;
    u8 padC[0x14 - 0xc];
    int unk14;
    u8 pad18[0x1c - 0x18];
    int slot;
    int otherSlot;
    int unk24;
} Ov020Battle;

typedef struct {
    u8 pad0[0x9ec];
    int unk9EC;
    int unk9F0;
} Unk_0228204c;

typedef struct {
    int attackerCopy;
    int attackerCount;
    int targetCopy[5];
    int targetCount[5];
    int canAttack[5];
} AttackSnapshot;

#define SLOT_PAIR(player, slot) ((u16)((u8)(player) | ((u8)(slot) << 8)))
#define CARD_TRIGGER(bits, player, slot, id) \
    ((((u32)(player) << 31) & 0x80000000) | (bits) | (((u32)(slot) << 16) & 0x1f0000) | ((id) & 0xffff))
#define COPY_AT(p, s) \
    ((u16)(func_ov020_021ca8b8(p, s)->player + (func_ov020_021ca8b8(p, s)->index << 1)))

extern Ov020Battle gOv020_Battle;
extern Unk_0228204c data_ov020_0228204c;
extern AttackSnapshot data_ov020_0227f9f0;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021da88c(int a, int b);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02232e70(AttackSnapshot *snapshot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int func_ov020_021c49e8(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_02232b2c(void);
extern void func_ov020_021d5ee8(int player, int index, int checkFlip, int card, int extra);
extern void func_ov020_021ddb08(int player, u16 card);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_02230a14(int player) {
    int other = gOv020_Battle.other;
    u32 slots = SLOT_PAIR(gOv020_Battle.player, gOv020_Battle.slot) |
                (SLOT_PAIR(other, gOv020_Battle.otherSlot) << 16);
    int attackerId = func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->id;
    int targetId = func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->id;

    switch (data_ov020_0228204c.unk9F0) {
    case 0:
        func_ov020_021da88c(0, 1);
        Ov020_QueueCommand((u16)((gOv020_Battle.player ? 0x8000 : 0) | 0x1a), (u16)gOv020_Battle.slot, 1, 0);
        gOv020_Battle.unk24 = 0;
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 1:
        func_ov020_02232e70(&data_ov020_0227f9f0);
        if (Ov020_SlotHasEffect(player, 0xb, 0x15ff) != 0) {
            if (Ov020_GetSlotEffectValue(1 - player, 0xb, 0x15ff) == -1) {
                Ov020_QueueAddPlayerEffect(1 - player, 0x15ff, 1, (u16)(gOv020_Battle.direct == 0));
            }
            Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x15ff, 1, 0);
        }
        if (gOv020_Battle.unk14 == 0 && func_ov020_021c49e8(gOv020_Battle.player, gOv020_Battle.slot) != 0) {
            switch (attackerId) {
            case 0x1524:
            case 0x15e0:
            case 0x17d7:
            case 0x17d8:
            case 0x1829:
                if (gOv020_Battle.direct == 0) {
                    func_ov020_021e04ec(CARD_TRIGGER(0x200000, gOv020_Battle.player, gOv020_Battle.slot, attackerId),
                                        COPY_AT(gOv020_Battle.player, gOv020_Battle.slot), slots);
                }
                break;
            }
        }
        if (~((func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->unk14 >> 1) & 1) &
            (func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->unkC &
             ~((func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->unk14 >> 5) & 1))) {
            switch (attackerId) {
            case 0x1419:
            case 0x14d6:
            case 0x1566:
            case 0x15d2:
                Ov020_QueueAddSlotEffect(gOv020_Battle.player, gOv020_Battle.slot, 0x14d6, 2, 0);
                break;
            case 0x1752:
                break;
            case 0x17df:
                if (gOv020_Battle.direct == 0 &&
                    func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unkC != 0 &&
                    func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unk8 != 0) {
                    func_ov020_021ddc08(gOv020_Battle.player, (u16)attackerId, gOv020_Battle.slot);
                    Ov020_DestroySlotBySourceId(gOv020_Battle.other, gOv020_Battle.otherSlot, 1, attackerId);
                    data_ov020_0228204c.unk9EC = 0xb;
                    data_ov020_0228204c.unk9F0 = 0;
                    return 0;
                }
                break;
            }
        }
        if (gOv020_Battle.direct == 0 && gOv020_Battle.unk14 == 0 &&
            func_ov020_021c49e8(gOv020_Battle.other, gOv020_Battle.otherSlot) != 0) {
            switch (targetId) {
            case 0x1829:
                func_ov020_021e04ec(CARD_TRIGGER(0x200000, gOv020_Battle.other, gOv020_Battle.otherSlot, targetId),
                                    COPY_AT(gOv020_Battle.other, gOv020_Battle.otherSlot), slots);
                break;
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 2:
        if (func_ov020_02232b2c() != 0) {
            data_ov020_0228204c.unk9EC = 0xb;
            data_ov020_0228204c.unk9F0 = 0;
            return 0;
        }
        if (gOv020_Battle.direct == 0) {
            if (func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unkC == 0) {
                func_ov020_021d5ee8(gOv020_Battle.other, gOv020_Battle.otherSlot, 0, 0, 0);
                func_ov020_021ddb08(gOv020_Battle.other,
                                    (u16)func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->id);
                gOv020_Battle.unk24 = func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->id;
            }
            if (((func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unk14 >> 5) & 1) == 0) {
                switch (targetId) {
                case 0x129c:
                    if (func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unk8 != 0) {
                        Ov020_QueueAddSlotEffect(gOv020_Battle.other, gOv020_Battle.otherSlot, (u16)targetId, 1, 0);
                    }
                    break;
                }
            }
        }
        if (gOv020_Battle.unk14 != 0) {
            return 1;
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 3:
        if (gOv020_Battle.direct == 0 && gOv020_Battle.other != gOv020_Battle.player) {
            switch (func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->id) {
            case 0x1286:
            case 0x1370:
            case 0x1476:
                if (gOv020_Battle.unk24 == 0) {
                    break;
                }
                /* fall through */
            case 0x148a:
                func_ov020_021e04ec(CARD_TRIGGER(0x28200000, gOv020_Battle.other, gOv020_Battle.otherSlot, targetId),
                                    COPY_AT(gOv020_Battle.other, gOv020_Battle.otherSlot), slots);
                break;
            }
        }
        func_ov020_02220e5c(0x14, slots);
        data_ov020_0228204c.unk9F0++;
        return 0;
    }
    return 1;
}
