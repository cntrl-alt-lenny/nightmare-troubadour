typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[1];
    u8 pad418[0x3b4];
} UnkPlayer;

extern Unk_Player data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern u32 Card_GetType(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForGraverobber(int player) {
    u32 i;
    UnkCard *card;
    int opponent = 1 - player;

    i = 0;
    if (data_ov020_02281060[opponent & 1].unk0 > i) {
        card = data_ov020_0228104c[opponent & 1].unk414;
        do {
            if (Card_GetType(card->id) == 0x16) {
                func_ov020_022222b8(opponent, 14, i);
            }
            i++;
            card++;
        } while (i < data_ov020_0228104c[opponent & 1].unk14);
    }
}
