typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 unk9[3];
    u16 unkC[3];
    u16 unk12;
    u8 unk14;
} Ov020Summon;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 unk0_14 : 1;
    u32 unk0_15 : 1;
    u32 unk0_16 : 16;
} SummonPayload;

extern Ov020Summon data_ov020_0227f840;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_02248b28(int player, int card, int faceUp, int count, u16 *list, int arg5);
extern void func_ov020_021b886c(int text, int low, int high);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueShowCardEffect(int player, u16 cardId);
extern int func_ov020_021be7f0(int player, int slot, int mode);
extern int func_ov020_021be6fc(int player, int slot);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int func_ov020_022441e8(int event);
extern int func_ov020_021ee454(void);
extern int func_ov020_021bdbe4(int copy);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern void func_ov020_0222af74(int summonPlayer, int summonSlot);
extern int func_ov020_021c49e8(int player, int slot);
extern void func_ov020_021d5df0(int a, int b, int c, int d, int unused);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_0224351c(void) {
    Ov020Summon *summon = &data_ov020_0227f840;
    SummonPayload payload;
    int tributes[3];
    int count;
    int attack;
    int defense;
    int i;
    int card;

    switch (summon->unk14) {
    case 0:
        if (summon->position == 2) {
            if (gOv020_PlayerTypes[summon->player] == 1) {
                data_ov020_0228204c.unkA04 = func_ov020_02248b28(summon->player,
                        summon->card, summon->faceUp,
                        summon->unk8, summon->unkC, 0);
            } else {
                func_ov020_021b886c(0xf7, summon->card, summon->faceUp);
            }
        }
        data_ov020_0227f840.unk14++;
        return 0;
    case 1:
        if (summon->position == 2) {
            summon->position = data_ov020_0228204c.unkA04;
            if (summon->position == 0) {
                summon->faceUp = 1;
            }
        }
        if (summon->faceUp) {
            Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x5e,
                    summon->card, 0, summon->unk8);
        }
        for (i = 0; i < summon->unk8; i++) {
            Ov020_QueueCommand(((u8)summon->unkC[i] ? 0x8000 : 0) | 0x48,
                    (u8)(summon->unkC[i] >> 8), 0, 0);
        }
        for (i = 0; i < summon->unk8; i++) {
            Ov020_TributeOwnSlot((u8)summon->unkC[i], (u8)(summon->unkC[i] >> 8));
            if (i > 0 && summon->unkC[i] == summon->unkC[i - 1]) {
                Ov020_QueueShowCardEffect(summon->player,
                        func_ov020_021ca8b8((u8)summon->unkC[i],
                                (u8)(summon->unkC[i] >> 8))->id);
            }
        }
        Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x4d,
                summon->card,
                summon->copy | ((summon->slot & 0xff) << 8),
                (summon->faceUp & 0xff) | ((summon->position & 0xff) << 8));
        count = 0;
        for (i = 0; i < summon->unk8; i++) {
            if (i == 0 || summon->unkC[i] != summon->unkC[i - 1]) {
                tributes[count++] = summon->unkC[i];
            }
        }
        switch (summon->card) {
        case 0x1388:
            if (summon->faceUp && count == 3) {
                attack = 0;
                defense = 0;
                for (i = 0; i < count; i++) {
                    attack += func_ov020_021be7f0(tributes[i] & 0xff,
                            ((u16)tributes[i] >> 8) & 0xff, 1);
                    defense += func_ov020_021be6fc(tributes[i] & 0xff,
                            ((u16)tributes[i] >> 8) & 0xff);
                }
                func_ov020_021d3e44(summon->player, summon->slot, attack / 10);
                Ov020_QueueAddSlotEffect(summon->player, summon->slot, 0x1388, 3,
                        defense / 10);
            }
            break;
        case 0x1654:
            if (summon->faceUp && count == 2) {
                attack = func_ov020_021be7f0(tributes[0] & 0xff,
                        ((u16)tributes[0] >> 8) & 0xff, 1) +
                    func_ov020_021be7f0(tributes[1] & 0xff,
                        ((u16)tributes[1] >> 8) & 0xff, 1);
                func_ov020_021d3e44(summon->player, summon->slot, attack);
            }
            break;
        case 0x1688:
            if (summon->faceUp && count == 1) {
                func_ov020_021d3e44(summon->player, summon->slot,
                        func_ov020_021be7f0(tributes[0] & 0xff,
                                ((u16)tributes[0] >> 8) & 0xff, 1) * 2);
            }
            break;
        }
        data_ov020_0227f840.unk14++;
        return 0;
    case 2:
        if (!summon->faceUp) {
            summon->unk14 = 9;
            return 0;
        }
        Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x2b,
                summon->card, summon->slot, 0);
        data_ov020_0227f840.unk14 = 3;
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return func_ov020_022441e8(0x1f);
    case 8:
        if (func_ov020_021ca8b8(summon->player, summon->slot)->id == 0) {
            return 1;
        }
        Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x43,
                summon->slot, data_ov020_0227f840.unk4, summon->unk8);
        data_ov020_0227f840.unk14++;
        return 0;
    case 9:
        if (func_ov020_021ee454()) {
            return 0;
        }
        for (i = 0; i < summon->unk8; i++) {
            card = func_ov020_021bdbe4(summon->unk9[i]);
            if (card == 0x14f3) {
                func_ov020_021e04ec(((summon->player << 31) & 0x80000000) | 0x500000 |
                            (card & 0xffff),
                        summon->unk9[i], 0);
            }
        }
        if (summon->unk8 >= 2) {
            for (i = 5; i < 10; i++) {
                if (func_ov020_021c4a40(summon->player, i, 0x1662)) {
                    func_ov020_021e04ec(((summon->player << 31) & 0x80000000) | 0x200000 |
                                (((u32)i << 16) & 0x1f0000) | 0x1662,
                            (u16)(func_ov020_021ca8b8(summon->player, i)->copyLow
                                + func_ov020_021ca8b8(summon->player, i)->copyHigh * 2), 0);
                }
            }
        }
        if (summon->faceUp) {
            func_ov020_0222af74(summon->player, summon->slot);
            if (func_ov020_021c49e8(summon->player, summon->slot)) {
                payload.player = summon->player;
                payload.slot = summon->slot;
                payload.unk0_14 = 1;
                payload.position = summon->position;
                payload.copy = func_ov020_021ca8b8(summon->player, summon->slot)->copyHigh * 2
                    + func_ov020_021ca8b8(summon->player, summon->slot)->copyLow;
                payload.unk0_15 = 0;
                switch (summon->card) {
                case 0x13b5:
                case 0x154b:
                    if (summon->unk8 < 3) {
                        break;
                    }
                    /* fall through */
                case 0x174d:
                    if (summon->unk8 == 0) {
                        break;
                    }
                    /* fall through */
                case 0x119a:
                case 0x120e:
                case 0x128a:
                case 0x128e:
                case 0x1293:
                case 0x1334:
                case 0x1341:
                case 0x14ac:
                case 0x14c6:
                case 0x14cc:
                case 0x1503:
                case 0x1526:
                case 0x1617:
                case 0x1694:
                case 0x16f8:
                case 0x170c:
                case 0x17ee:
                case 0x1807:
                case 0x180b:
                case 0x180c:
                    func_ov020_021e04ec(((summon->player << 31) & 0x80000000) | 0xc200000 |
                                ((summon->slot << 16) & 0x1f0000) |
                                (summon->card & 0xffff),
                            payload.copy, *(u32 *)&payload);
                    break;
                }
            }
            if (~((func_ov020_021ca8b8(summon->player, summon->slot)->unk14 >> 1) & 1) &
                (func_ov020_021ca8b8(summon->player, summon->slot)->unkC &
                 ~((func_ov020_021ca8b8(summon->player, summon->slot)->unk14 >> 5) & 1))) {
                switch (summon->card) {
                case 0x12b4:
                    if (summon->position == 0) {
                        func_ov020_021d5df0(summon->player, summon->slot, 0, 0, 0);
                    }
                    break;
                case 0x133d:
                case 0x13e8:
                    func_ov020_021ddc08(summon->player, summon->card, summon->slot);
                    Ov020_DestroySlotBySourceId(summon->player, summon->slot, 0, 0);
                    break;
                }
            }
        }
        data_ov020_0227f840.unk14++;
        return 0;
    }
    return 1;
}
