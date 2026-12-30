typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 1;
    u32 unk0_15 : 17;
    u8 pad4[0x10];
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
} UnkCommandQueue;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_SetDuelRecord(int id, int value);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);

void func_ov020_021d2158(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;
    int flags = gOv020_CommandQueue.b;
    int count = gOv020_CommandQueue.c;
    Unk_021ca8b8 *card = func_ov020_021ca8b8(player, slot);
    int marked = flags & 1;

    if (marked) {
        card->unk0_14 = 1;
        if (player == gOv020_DuelInfo.unk4) {
            switch (card->id) {
            case 0xfe9:
                Ov020_SetDuelRecord(0x23, 1);
                break;
            case 0x1117:
                Ov020_SetDuelRecord(0x24, 1);
                break;
            case 0x111c:
                Ov020_SetDuelRecord(0x25, 1);
                break;
            case 0x1122:
                Ov020_SetDuelRecord(0x26, 1);
                break;
            case 0x112e:
                Ov020_SetDuelRecord(0x27, 1);
                break;
            case 0x128c:
                Ov020_SetDuelRecord(0x28, 1);
                break;
            case 0x1386:
                Ov020_SetDuelRecord(0x29, 1);
                break;
            case 0x1387:
                Ov020_SetDuelRecord(0x2a, 1);
                break;
            case 0x1388:
                Ov020_SetDuelRecord(0x2b, 1);
                break;
            case 0x138a:
                Ov020_SetDuelRecord(0x2c, 1);
                break;
            case 0x146e:
                Ov020_SetDuelRecord(0x2d, 1);
                break;
            case 0x15b4:
                Ov020_SetDuelRecord(0x2e, 1);
                break;
            case 0x1645:
                Ov020_SetDuelRecord(0x2f, 1);
                break;
            case 0x17ee:
                Ov020_SetDuelRecord(0x30, 1);
                break;
            case 0x183d:
                Ov020_SetDuelRecord(0x31, 1);
                break;
            }
        }
    }
    if (flags & 4) {
        func_ov020_021ca8b8(player, slot)->unk14 |= 8;
        func_ov020_021ca8b8(player, slot)->unk14 |= 0x20000;
        switch (card->id) {
        case 0x1578:
        case 0x1670:
        case 0x1671:
        case 0x1672:
            if (marked) {
                if (player == (gOv020_DuelInfo.unk4 ^ 1)) {
                    Ov020_AddToDuelRecord(0xa, 1);
                }
                break;
            }
            /* fall through */
        default:
            if (player == gOv020_DuelInfo.unk4) {
                Ov020_AddToDuelRecord(0xa, 1);
            }
            break;
        }
    } else {
        func_ov020_021ca8b8(player, slot)->unk14 |= 0x10000;
        if (player == gOv020_DuelInfo.unk4 && count) {
            Ov020_AddToDuelRecord(9, 1);
        }
    }
    func_ov020_021ca198(player, slot, 1, 0);
    gOv020_CommandQueue.active = 0;
}
