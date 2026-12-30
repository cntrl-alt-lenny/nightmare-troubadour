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
    u8 pad0[0x10];
    u32 deckCount;
    u8 pad14[0x144];
    Ov020CardWord hand[80];
    Ov020CardWord deck[80];
    u8 pad3d8[0x3f4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021c6078(int player, int copy);
extern int func_0202af8c(int card);
extern int func_0202ab44(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForLevelFourHandSummon(int player, int unusedEffectId, int index) {
    Ov020CardWord *card = &data_ov020_0228104c[player & 1].hand[index];
    int id = card->id;

    if (func_ov020_021c6078(player, card->copyHigh * 2 + card->copyLow) != 4) {
        return;
    }
    if (func_0202af8c(id) != 0) {
        return;
    }
    if (func_0202ab44(id) == 0) {
        return;
    }
    func_ov020_022222b8(player, 11, index);
}
