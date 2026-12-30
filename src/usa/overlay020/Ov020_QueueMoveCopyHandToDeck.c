#include "../game/ov020_card_word.h"

typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueMoveCopyHandToDeck(int player, int index, int onTop) {
    Ov020CardWord *card = Ov020_GetCardWord(player, 0xb, index);
    int owner = card->player;
    int copy = owner + (card->index << 1);
    int toBottom = !onTop;

    Ov020_QueueCommand(0x3e, ((u8)copy << 6) | ((player & 1) | 0x16),
            (toBottom << 6) | ((owner & 1) | 0x1a), 0);
}
