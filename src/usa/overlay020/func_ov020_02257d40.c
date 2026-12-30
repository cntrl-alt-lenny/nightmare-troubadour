#include "../game/ov020_board.h"

typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int Ov020_ScrollHandToCard(Ov020HandView *hand, int index);

void func_ov020_02257d40(Ov020HandView *hand, Ov020BoardCard *src) {
    Ov020BoardCard *dst;
    int index;

    hand->count++;
    Ov020_ScrollHandToCard(hand, hand->count - 1);
    dst = &hand->cards[hand->count - 1 - hand->first];
    dst->active = src->active;
    dst->extraRotation = src->extraRotation;
    dst->angle = src->angle;
    dst->flip = src->flip;
    dst->moveTicks = src->moveTicks;
    dst->x = src->x;
    dst->y = src->y;
    dst->location = src->location;
    dst->cardId = src->cardId;
    dst->flashTicks = src->flashTicks;
    index = hand->count - 1;
    hand->revealed[index / 32] &= ~(1u << (index & 0x1f));
}
