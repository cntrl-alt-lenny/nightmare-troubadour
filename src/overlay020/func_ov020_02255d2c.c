typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u32 deckCount;
    u8 pad14[0x144];
    Ov020CardWord hand[80];
    Ov020CardWord deck[80];
    u8 pad3d8[0x3f4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9b4[0x58];
    int unkA0C;
    u8 padA10[0x18];
    int unkA28;
    int unkA2C;
} Unk_0228204c;

extern UnkCount gOv020_HandCounts[];
extern UnkPlayer gOv020_Duel[];
extern Unk_0228204c data_ov020_0228204c;
extern int func_ov020_021c9f7c(int player);
extern int func_ov020_0223cbec(int player, int copy);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021c346c(int player, int cardId, int exceptPosition);
extern int Ov020_CountSpellsAndTraps(int a);
extern int Ov020_StartSelectedSummon(int normalOrSet, int special, int options);

int func_ov020_02255d2c(int player) {
    u32 i;
    int id, shouldSummon;
    Ov020CardWord *card;

    if (!func_ov020_021c9f7c(player)) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[player & 1].unk0) {
        card = gOv020_Duel[player & 1].hand;
        do {
            id = card->id;
            if (func_ov020_0223cbec(player, card->copyLow + (card->copyHigh << 1)) & 0x10) {
                shouldSummon = 0;
                switch (id) {
                case 0x1386:
                case 0x1387:
                case 0x1388:
                    shouldSummon = 1;
                    break;
                case 0x147b:
                    shouldSummon = gOv020_Duel[player & 1].handCount == 1;
                    break;
                case 0x154b:
                    shouldSummon = Ov020_CountMonsters(1 - player) &&
                            func_ov020_021c346c(player, id, -1) >= 3;
                    break;
                case 0x13b5:
                    shouldSummon = Ov020_CountSpellsAndTraps(1 - player) &&
                            func_ov020_021c346c(player, id, -1) >= 3;
                    break;
                }
                if (shouldSummon) {
                    data_ov020_0228204c.unkA28 = player;
                    data_ov020_0228204c.unkA2C = player;
                    {
                        Ov020CardWord *selected = gOv020_Duel[player & 1].hand;
                        int copy = selected[i].copyLow + (selected[i].copyHigh << 1);
                        data_ov020_0228204c.unkA0C = copy;
                    }
                    Ov020_StartSelectedSummon(1, 0, 1);
                    return 1;
                }
            }
            card++;
            i++;
        } while (i < gOv020_Duel[player & 1].handCount);
    }
    return 0;
}
