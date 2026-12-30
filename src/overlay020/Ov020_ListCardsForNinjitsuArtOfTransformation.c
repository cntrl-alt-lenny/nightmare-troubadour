typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u32 deckCount;
    u8 pad14[0x144];
    Ov020CardWord hand[80];
    Ov020CardWord deck[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_0228105c[];

extern u32 Card_GetType(int id);
extern u32 Card_GetLevel(int id);
extern int func_ov020_021c6078(int player, int copy);
extern int func_0202ab44(int id);
extern int func_0202af8c(int card);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForNinjitsuArtOfTransformation(int player, int unusedEffectId, u32 maxLevel) {
    u32 i;

    i = 0;
    if (i < data_ov020_02281058[player & 1].count) {
        do {
            int id = data_ov020_0228104c[player & 1].hand[i].id;
            u32 type = Card_GetType(id);

            if (type == 10 || type == 11 || type == 16) {
                if (func_ov020_021c6078(player,
                            data_ov020_0228104c[player & 1].hand[i].index * 2
                                    + data_ov020_0228104c[player & 1].hand[i].player) <= maxLevel
                    && func_0202ab44(id) != 0 && func_0202af8c(id) == 0
                    && Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                            data_ov020_0228104c[player & 1].hand[i].index * 2
                                    + data_ov020_0228104c[player & 1].hand[i].player) == 0) {
                    func_ov020_022222b8(player, 0xb, i);
                }
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].handCount);
    }
    i = 0;
    if (i < data_ov020_0228105c[player & 1].count) {
        do {
            int id = data_ov020_0228104c[player & 1].deck[i].id;
            u32 type = Card_GetType(id);

            if (type == 10 || type == 11 || type == 16) {
                if (Card_GetLevel(id) <= maxLevel
                    && func_0202ab44(id) != 0 && func_0202af8c(id) == 0
                    && Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                            data_ov020_0228104c[player & 1].deck[i].index * 2
                                    + data_ov020_0228104c[player & 1].deck[i].player) == 0) {
                    func_ov020_022222b8(player, 0xd, i);
                }
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].deckCount);
    }
}
