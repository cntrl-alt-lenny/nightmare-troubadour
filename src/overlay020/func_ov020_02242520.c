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
    u8 pad9[3];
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
extern int Card_IsToken(int id);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern u32 Ov020_FindCard(u32 copy);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c49e8(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02242520(void) {
    SummonPayload payload;
    int triggers;
    u16 found;
    Ov020Summon *summon = &data_ov020_0227f840;

    switch (summon->unk14) {
    case 0:
        if (summon->position == 2) {
            if (gOv020_PlayerTypes[summon->player] == 1) {
                data_ov020_0228204c.unkA04 = func_ov020_02248b28(summon->player,
                        summon->card, summon->faceUp,
                        summon->unk8, summon->unkC, 1);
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
                    summon->card, 0, 5);
        }
        data_ov020_0227f840.unk14++;
        return 0;
    case 2:
        if (Card_IsToken(summon->card)) {
            Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x46,
                    (u16)((u8)(summon->faceUp | (summon->position << 1) |
                               (summon->slot << 4)) << 8),
                    summon->card, 0);
        } else {
            if (summon->card == 0x1578) {
                Ov020_QueueAddPlayerEffect(summon->player,
                        (u16)summon->card, 1, 0);
            }
            Ov020_QueueCommand(0x2c,
                    (summon->player & 0xff) | ((summon->slot & 0xff) << 8),
                    summon->copy,
                    (summon->faceUp & 0xff) | ((summon->position & 0xff) << 8));
            if (summon->unk4 & 1) {
                switch (summon->card) {
                case 0x13a6:
                    Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                            summon->card, 5, 0);
                    break;
                case 0x1472:
                case 0x1636:
                    found = Ov020_FindCard(summon->copy);
                    Ov020_QueueAddSlotEffect(summon->player, summon->slot, 0x1472, 5, found);
                    break;
                }
            }
        }
        data_ov020_0227f840.unk14 = 8;
        return 0;
    case 8:
        if (func_ov020_021ca8b8(summon->player, summon->slot)->id == 0) {
            return 1;
        }
        Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x43,
                summon->slot, data_ov020_0227f840.unk4,summon->unk8);
        data_ov020_0227f840.unk14++;
        return 0;
    case 9:
        switch (summon->unk6) {
        case 0x14a7:
        case 0x14f7:
            Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                    summon->unk6, 3, 0);
            break;
        case 0x151e:
            Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                    summon->unk6, 1, 1);
            break;
        case 0x15ed:
            Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                    summon->unk6, 1, 0);
            break;
        case 0x16a4:
        case 0x17be:
            Ov020_QueueAddSlotEffect(summon->player, summon->slot,
                    summon->unk6, 2, 0);
            break;
        }
        if (func_ov020_021c49e8(summon->player, summon->slot)) {
            triggers = 0;
            switch (summon->card) {
            case 0x12b1:
            case 0x1388:
            case 0x14fc:
            case 0x167c:
            case 0x16f8:
            case 0x16fb:
            case 0x17ee:
            case 0x1807:
            case 0x180b:
            case 0x180c:
                triggers = 1;
                break;
            case 0x16f7:
                if (data_ov020_0227f840.unk4 & 0x20) {
                    triggers = 1;
                }
                break;
            case 0x185c:
                if (summon->unk6 == summon->card) {
                    triggers = 1;
                }
                break;
            }
            if (triggers) {
                payload.player = summon->player;
                payload.slot = summon->slot;
                payload.unk0_14 = 1;
                payload.position = summon->position;
                payload.copy = func_ov020_021ca8b8(summon->player, summon->slot)->copyHigh * 2
                    + func_ov020_021ca8b8(summon->player, summon->slot)->copyLow;
                payload.unk0_15 = 0;
                func_ov020_021e04ec(((summon->player << 31) & 0x80000000) | 0x10200000 |
                            ((summon->slot << 16) & 0x1f0000) |
                            (summon->card & 0xffff),
                        payload.copy, *(u32 *)&payload);
            }
        }
        /* The results of these three calls are not used. */
        func_ov020_021ca8b8(summon->player, summon->slot);
        func_ov020_021ca8b8(summon->player, summon->slot);
        func_ov020_021ca8b8(summon->player, summon->slot);
        data_ov020_0227f840.unk14++;
        return 0;
    }
    return 1;
}
