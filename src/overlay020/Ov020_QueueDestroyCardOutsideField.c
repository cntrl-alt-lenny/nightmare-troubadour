typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[4];
    int unk9B8;
} Unk_0228204c;

typedef union {
    u32 raw;
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 bit9 : 1;
        u32 sourcePlayer : 1;
        u32 destination : 4;
        u32 unk0_15 : 17;
    } bits;
} Ov020PileDeparture;

#define COPY_AT(card) ((card)->player + ((card)->index << 1))
#define PLAYER_BIT(player) (((player) << 31) & 0x80000000)

extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountActiveCards(int id);
extern int Card_IsToken(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0222a378(int side, int count);
extern int Card_IsMonster(int id);
extern int func_0202c180(int id);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int Card_IsRitualMonster(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern void func_ov020_021ddbbc(int player, int area, u16 cardId, int index);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void func_ov020_02220e5c(int event, u32 details);

void Ov020_QueueDestroyCardOutsideField(int player, int area, int unused,
        const Ov020CardWord *card, int opposing) {
    u16 id = card->id;
    int skipGrave = Ov020_CountActiveCards(0x1332) > 0;
    int pending;
    int nonTokenToGrave = 0;
    int destination;
    int flags;
    int allowed;
    int i;

    if (!skipGrave && Card_IsToken(id) == 0) {
        nonTokenToGrave = 1;
    }
    {
        Ov020PileDeparture event = {0};

        pending = 0;
        event.bits.copy = COPY_AT(card);
        event.bits.player = player;
        event.bits.bit9 = 1;
        event.bits.sourcePlayer = player ^ opposing;
        flags = 2;
        if (skipGrave) {
            destination = 0xf;
        } else {
            destination = 0xe;
        }
        event.bits.destination = destination;
        if (opposing) {
            flags |= 1;
        }
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x30),
                (u16)((u8)area | (event.bits.copy << 8)), (u16)skipGrave, (u16)flags);
        if (nonTokenToGrave) {
            func_ov020_0222a378(card->player, 1);
        }
        switch (id) {
        case 0x106d:
            if (!skipGrave && opposing && area == 0xd) {
                pending = 1;
            }
            break;
        case 0x1793:
        case 0x1794:
        case 0x1799:
            if (!skipGrave && opposing && area == 0xb && card->player == player) {
                pending = 1;
            }
            break;
        case 0x179a:
            if (!skipGrave && area == 0xb) {
                pending = 1;
            }
            break;
        case 0x1653:
        case 0x1655:
            if (!skipGrave && opposing && card->player == player) {
                pending = 1;
            }
            break;
        case 0x1185:
        case 0x12a2:
        case 0x1309:
        case 0x13e3:
        case 0x14e9:
        case 0x163f:
        case 0x1687:
        case 0x16f5:
            if (!skipGrave) {
                pending = 1;
            }
            break;
        }
        if (nonTokenToGrave && Card_IsMonster(id) && func_0202c180(id)) {
            for (i = 0; i < 2; i++) {
                if (func_ov020_021c4a40(i, 10, 0x169f)) {
                    func_ov020_021e04ec(PLAYER_BIT((u32)i) | 0x3c000000 |
                            (((card->player != i) << 24) & 0x1000000) | 0x2a169f,
                            (u16)(func_ov020_021ca8b8(i, 10)->card.player +
                            (func_ov020_021ca8b8(i, 10)->card.index << 1)), event.raw);
                }
            }
        }
        if (nonTokenToGrave && Card_IsRitualMonster(id)) {
            for (i = 0; i < 2; i++) {
                if (func_ov020_021c4a40(i, 10, 0x187f)) {
                    func_ov020_021e04ec(PLAYER_BIT((u32)i) | 0x3c000000 |
                            (((card->player != i) << 24) & 0x1000000) | 0x2a187f,
                            (u16)(func_ov020_021ca8b8(i, 10)->card.player +
                            (func_ov020_021ca8b8(i, 10)->card.index << 1)), event.raw);
                }
            }
        }
        allowed = Ov020_IsCardProhibited(id, COPY_AT(card)) == 0;
        switch (id) {
        case 0x14a5:
        case 0x16f9:
            if (allowed && nonTokenToGrave) {
                func_ov020_021ddbbc(card->player, 0xe, card->id, (u16)COPY_AT(card));
                Ov020_QueueAddPlayerEffect(card->player, id, 1, (u16)COPY_AT(card));
            }
            break;
        case 0x1466:
            if (player == card->player && nonTokenToGrave && opposing) {
                Ov020_QueueAddPlayerEffect(player, (u16)card->id, 1, (u16)COPY_AT(card));
            }
            break;
        case 0x1522:
            if (player == card->player && nonTokenToGrave && opposing) {
                int turns;

                if (card->player == data_ov020_0228204c.unk9B0) {
                    turns = (data_ov020_0228204c.unk9B8 != 0) << 1;
                } else {
                    turns = 1;
                }
                Ov020_QueueAddPlayerEffect(player, id, (u16)(1 | ((u8)(turns & 15) << 4)),
                        (u16)COPY_AT(card));
            }
            break;
        case 0x185c:
            if (nonTokenToGrave) {
                int turns;

                if (card->player == data_ov020_0228204c.unk9B0) {
                    turns = (data_ov020_0228204c.unk9B8 != 0) << 1;
                } else {
                    turns = 1;
                }
                Ov020_QueueAddPlayerEffect(card->player, id,
                        (u16)(1 | ((u8)(turns & 15) << 4)), (u16)COPY_AT(card));
            }
            break;
        }
        if (pending) {
            func_ov020_021e04ec(PLAYER_BIT(card->player) | 0x3c4e0000 | (id & 0xffff),
                    (u16)COPY_AT(card), event.raw);
        }
        func_ov020_02220e5c(0x1e, event.raw);
    }
}
