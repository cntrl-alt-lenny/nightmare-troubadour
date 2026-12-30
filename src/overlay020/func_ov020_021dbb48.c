typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} CardWord;

typedef struct {
    u32 count;
    char pad4[0x7c8];
} PlayerCount;

typedef struct {
    char pad0[0x10];
    u32 deckCount;
    char pad14[4];
    u32 extraCount;
    char pad1c[0x27c];
    CardWord deck[80];
    CardWord extra[1];
    char pad3dc[0x3f0];
} Player;

extern Player data_ov020_0228104c[];
extern PlayerCount data_ov020_0228105c[];
extern PlayerCount data_ov020_02281064[];

extern int Card_HasSameName(int first, int second);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021dbb48(int player, int cardId, int all, int opposing) {
    CardWord *extraCard;
    int count;
    u32 i;
    u32 j;
    CardWord *deckCard;
    Player *row;

    count = 0;
    i = 0;
    if (i < data_ov020_0228105c[player & 1].count) {
        row = &data_ov020_0228104c[player & 1];
        deckCard = row->deck;
        do {
            if (Card_HasSameName(deckCard->id, cardId)) {
                if (all == 0 && count != 0) {
                    break;
                }
                count++;
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x32),
                        (u16)((((deckCard->player + (deckCard->index << 1)) & 0xff) << 8) | 0xd),
                        (u16)(opposing ? 1 : 0), 0);
            }
            deckCard++;
            i++;
        } while (i < row->deckCount);
    }
    j = 0;
    if (j < data_ov020_02281064[player & 1].count) {
        row = &data_ov020_0228104c[player & 1];
        extraCard = row->extra;
        do {
            if (Card_HasSameName(extraCard->id, cardId)) {
                if (all == 0 && count != 0) {
                    return;
                }
                count++;
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x32),
                        (u16)((((extraCard->player + (extraCard->index << 1)) & 0xff) << 8) | 0xc),
                        (u16)(opposing ? 1 : 0), 0);
            }
            extraCard++;
            j++;
        } while (j < row->extraCount);
    }
}
