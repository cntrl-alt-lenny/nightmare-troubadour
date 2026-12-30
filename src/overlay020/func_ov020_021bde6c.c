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

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_0228105c[];

int func_ov020_021bde6c(int player, int copy) {
    u32 i = 0;

    if (i < data_ov020_0228105c[player & 1].count) {
        Ov020CardWord *card;
        UnkPlayer *p;

        p = &data_ov020_0228104c[player & 1];
        card = p->deck;
        do {
            if (copy == card->copyLow + card->copyHigh * 2) {
                return i;
            }
            i++;
            card++;
        } while (i < p->deckCount);
    }
    return -1;
}
