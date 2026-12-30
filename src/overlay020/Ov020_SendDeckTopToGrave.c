typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unkE : 8;
    u32 index : 7;
    u32 unk1D : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    char pad4[0x7c8];
} Unk_Player;

typedef struct {
    char pad0[0x298];
    Ov020CardWord deck[1];
    char pad29C[0x530];
} UnkPlayer;

extern Unk_Player data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021dc4ac(int player, int a);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021ddbbc(int player, int area, u16 cardId, int index);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_0222a378(int side, int count);
extern void func_ov020_02220e5c(int event, u32 details);

void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect) {
    int i;
    int otherCount = 0;
    Ov020CardWord *card;

    if ((u32)count >= data_ov020_0228105c[player & 1].unk0) {
        count = data_ov020_0228105c[player & 1].unk0;
    }
    if (Ov020_CountActiveCards(0x1332)) {
        func_ov020_021dc4ac(player, count);
        return;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x54), (u16)count, 0, (u16)opposingEffect);
    for (i = 0; i < count; i++) {
        card = &data_ov020_0228104c[player & 1].deck[i];
        otherCount += player ^ card->player;
        switch (card->id) {
        case 0x14a5:
        case 0x16f9:
            func_ov020_021ddbbc(card->player, 0xe, (u16)card->id,
                    (u16)(card->player + card->index * 2));
            Ov020_QueueAddPlayerEffect(card->player, (u16)card->id, 1,
                    (u16)(card->player + card->index * 2));
            break;
        case 0x106d:
        case 0x1653:
        case 0x1655:
            if (!opposingEffect) {
                break;
            }
            /* fall through */
        case 0x1185:
        case 0x12a2:
        case 0x1309:
        case 0x13e3:
        case 0x1687:
        case 0x16f5:
            func_ov020_021e04ec(((player << 31) & 0x80000000) | 0x384e0000 | (card->id & 0xffff),
                    (u16)(card->player + card->index * 2), 0);
            break;
        }
    }
    func_ov020_0222a378(player, count - otherCount);
    func_ov020_0222a378(1 - player, otherCount);
    func_ov020_02220e5c(0x1c, 0);
}
