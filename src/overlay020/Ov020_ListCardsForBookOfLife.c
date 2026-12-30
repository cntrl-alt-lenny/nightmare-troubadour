typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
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
extern int Card_IsMonster(int id);
extern int func_ov020_021c5168(int player, int gravePlayer, int graveIndex);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForBookOfLife(int player, int unusedCard, int opposingGrave) {
    if (opposingGrave == 0) {
        u32 i = 0;

        if (data_ov020_02281060[player & 1].unk0 > i) {
            do {
                if (Card_GetType(data_ov020_0228104c[player & 1].unk414[i].id) == 2 &&
                        func_ov020_021c5168(player, player, i) != 0) {
                    func_ov020_022222b8(player, 0xe, i);
                }
                i++;
            } while (i < data_ov020_0228104c[player & 1].unk14);
        }
    } else {
        UnkCard *card;
        int other = 1 - player;
        UnkPlayer *owner;
        u32 i = 0;

        if (data_ov020_02281060[other & 1].unk0 > i) {
            owner = &data_ov020_0228104c[other & 1];
            card = owner->unk414;
            do {
                if (Card_IsMonster(card->id) != 0) {
                    func_ov020_022222b8(other, 0xe, i);
                }
                i++;
                card++;
            } while (i < owner->unk14);
        }
    }
}
