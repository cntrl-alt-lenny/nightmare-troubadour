typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern Unk_Card *Ov020_GetCardWord(int player, int loc, int idx);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueMoveCopyHandToDeck(int player, int index, int onTop) {
    Unk_Card *card = Ov020_GetCardWord(player, 0xb, index);
    int owner = card->player;
    int copy = owner + (card->index << 1);
    int toBottom = !onTop;

    Ov020_QueueCommand(0x3e, ((u8)copy << 6) | ((player & 1) | 0x16),
            (toBottom << 6) | ((owner & 1) | 0x1a), 0);
}
