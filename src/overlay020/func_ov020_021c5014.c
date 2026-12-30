typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x590];
    Ov020CardWord unk590[(0x7cc - 0x590) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);
extern int func_0202ab44(int card);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Card_IsToon(int id);
extern int func_0202af8c(int card);
extern int Ov020_HasFaceUpToonWorld(int arg);

int func_ov020_021c5014(int player, int cardPlayer, int index) {
    Ov020CardWord *cards = data_ov020_0228104c[cardPlayer & 1].unk590;
    int id = cards[index].id;

    if (Ov020_PassesRevivalMarkCheck(&cards[index]) == 0) {
        return 0;
    }
    if (func_0202ab44(id) == 0) {
        return 0;
    }
    switch (id) {
    case 0x14fc:
        if (Ov020_CountFaceUpCardsOf(player, 0x1414) == 0) {
            return 0;
        }
        break;
    case 0x1578:
        if ((func_ov020_021ca8b8(player, 0xb)->unk14 >> 17) & 1) {
            return 0;
        }
        if (Ov020_SlotHasEffect(player, 0xb, 0x12f3) != 0) {
            return 0;
        }
        break;
    }
    if (Card_IsToon(id) != 0 && func_0202af8c(id) != 0) {
        if (Ov020_HasFaceUpToonWorld(player) == 0) {
            return 0;
        }
    }
    return 1;
}
