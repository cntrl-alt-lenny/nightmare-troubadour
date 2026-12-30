typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020BoardLocation location;
    int cardId;
    int flashTicks;
} Ov020BoardCard;

typedef struct {
    Ov020BoardCard cards[8];
    int player;
    int count;
    int first;
    char padAC[0x10];
    u32 revealed[4];
} Ov020HandView;

extern int Ov020_ScrollHandToCard(Ov020HandView *hand, int index);

void func_ov020_02259f0c(Ov020HandView *hand, Ov020BoardCard *src) {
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
    hand->revealed[index / 32] &= ~(1 << (index & 0x1f));
}
